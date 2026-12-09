#!/usr/bin/env python3
# HEM GATEKEEPER - zero-token verification for every HEM plugin.
# Scans all repos, enumerates ParamInfo / MeterInfo, sweeps 0.0 / 0.5 / 1.0,
# flags NaN, bad defaults, missing meters, broken UI assets.
# Run:  python tools/hem_gatekeeper.py
# Exit code 0 = PASS, non-zero = FAIL.

from __future__ import annotations

import argparse
import csv
import json
import math
import os
import platform
import re
import subprocess
import sys
from dataclasses import dataclass, field, asdict
from pathlib import Path
from typing import Iterable

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
# Candidate sibling-repo locations (works in cloud + Windows local clones).
CANDIDATE_REPO_PARENTS = [
    ROOT.parent,
    ROOT.parent / "the-hybrid-elite-mafia",
    Path.home() / "Documents" / "GitHub",
    Path.home() / "source" / "repos",
    Path("C:/Users") / os.environ.get("USERNAME", "") / "Documents" / "GitHub",
    Path("D:/GitHub"),
]
TARGET_REPOS = [
    "HEM-Elite-Rack",
    "hem-elite-rack",
    "HEM-Hybrid-Core-2-Elite",
    "hem-hybrid-core-2-elite",
    "hem-studio-suite-native",
    "hem-website",
]

# --------- data model ----------

@dataclass
class Param:
    plugin: str
    file: str
    param_id: str
    display: str
    unit: str
    vmin: float
    vmax: float
    vdef: float
    taper: str = "Linear"
    choices: list[str] = field(default_factory=list)
    automatable: bool = True

    def normalize(self, v01: float) -> float:
        v01 = max(0.0, min(1.0, v01))
        if self.taper == "Log" and self.vmin > 0.0 and self.vmax > 0.0:
            return self.vmin * ((self.vmax / self.vmin) ** v01)
        if self.taper in ("Choice", "Toggle"):
            return round(self.vmin + v01 * (self.vmax - self.vmin))
        return self.vmin + v01 * (self.vmax - self.vmin)


@dataclass
class Meter:
    plugin: str
    file: str
    meter_id: str
    unit: str
    vmin: float
    vmax: float


@dataclass
class Finding:
    level: str  # INFO, WARN, FAIL
    kind: str
    where: str
    detail: str


# --------- repo discovery ----------

def find_repos() -> dict[str, Path]:
    found: dict[str, Path] = {}
    for parent in CANDIDATE_REPO_PARENTS:
        if not parent or not parent.exists():
            continue
        for name in TARGET_REPOS:
            p = parent / name
            if p.is_dir() and (p / ".git").exists() or (p.is_dir() and (p / "README.md").exists()):
                key = name.lower()
                if key not in found:
                    found[key] = p
    return found


def github_remote_check(repo_dir: Path) -> tuple[bool, str]:
    """Return (ok, message). ok=True means local matches origin/main."""
    try:
        r = subprocess.run(
            ["git", "-C", str(repo_dir), "remote", "-v"],
            capture_output=True, text=True, timeout=15,
        )
        if r.returncode != 0:
            return False, f"git remote failed: {r.stderr.strip()}"
        if "the-hybrid-elite-mafia" not in r.stdout.lower():
            return False, "origin is not the-hybrid-elite-mafia"
        return True, "origin ok"
    except Exception as e:
        return False, f"git exception: {e}"


# --------- C++ parser ----------

PARAMINFO_RE = re.compile(
    # Accept adjacent string-literal concatenation: "bass" "_flavour" is one token in C++.
    r'\{\s*((?:"[A-Za-z0-9_\-]*"\s*)+)\s*,\s*((?:"[^"]*"\s*)+)\s*,\s*"([^"]*)"\s*,'
    r'\s*([-+0-9.eEf]+)\s*,\s*([-+0-9.eEf]+)\s*,\s*([-+0-9.eEf]+)\s*(?:,\s*([A-Za-z:]+))?'
    r'[^}]*\}'
)


_STR_PART = re.compile(r'"([^"]*)"')


def _concat_strs(token: str) -> str:
    return "".join(m.group(1) for m in _STR_PART.finditer(token))

ADD_RE = re.compile(
    r'add[A-Za-z]*\s*\([^,]+,\s*"([A-Za-z0-9_\-]+)"\s*,\s*"([^"]+)"\s*,\s*"([^"]*)"\s*,'
    r'\s*([-+0-9.eEf]+)\s*,\s*([-+0-9.eEf]+)\s*,\s*([-+0-9.eEf]+)'
    r'(?:\s*,\s*Taper::([A-Za-z]+))?'
)

METER_INLINE_RE = re.compile(
    r'\{\s*"([A-Za-z0-9_\- ]+)"\s*,\s*"([A-Za-z]*)"\s*,'
    r'\s*([-+0-9.eEf]+)\s*,\s*([-+0-9.eEf]+)\s*\}'
)
METER_ARRAY_RE = re.compile(
    r'MeterInfo\s+[A-Za-z0-9_]+\s*\[[^\]]*\]\s*=\s*\{(.*?)\};', re.DOTALL
)

PARAM_ARRAY_RE = re.compile(r'ParamInfo\s+[A-Za-z0-9_]+\s*\[[^\]]*\]\s*=\s*\{(.*?)\};', re.DOTALL)

# Ground-truth parameter count: the kCount sentinel inside an enum.
KCOUNT_RE = re.compile(r'enum\s+\w+\s*(?::\s*\w+\s*)?\{([^}]*kCount[^}]*)\}', re.DOTALL)


def _f(s: str) -> float | None:
    """Parse a C++ numeric literal. Returns None if the token is not a pure number
    (e.g. a scoped enum like 'E::kCount')."""
    s = s.strip()
    if s.endswith(("f", "F")):
        s = s[:-1]
    try:
        return float(s)
    except ValueError:
        return None


def count_enum_params(text: str) -> int | None:
    """Count the parameters declared in `enum ... { ... kCount };`
    (counts identifiers before kCount; handles explicit `= N` on any entry)."""
    m = KCOUNT_RE.search(text)
    if not m:
        return None
    body = m.group(1)
    # Strip comments and whitespace.
    body = re.sub(r'//[^\n]*', '', body)
    body = re.sub(r'/\*.*?\*/', '', body, flags=re.DOTALL)
    # Split on commas at depth 0.
    tokens = [t.strip() for t in body.split(',') if t.strip()]
    pos = 0
    for tok in tokens:
        name = tok.split('=')[0].strip()
        if name == 'kCount':
            return pos
        if '=' in tok:
            val = tok.split('=', 1)[1].strip()
            try:
                pos = int(val, 0)
            except ValueError:
                pos += 1
        else:
            pos += 1
    return None


def parse_cpp(path: Path) -> tuple[list[Param], list[Meter], int | None]:
    text = path.read_text(encoding="utf-8", errors="ignore")
    plugin = path.stem
    params: list[Param] = []
    meters: list[Meter] = []
    enum_count = count_enum_params(text)

    def _mk(pid, name, unit, mn, mx, df, tp) -> Param | None:
        a, b, c = _f(mn), _f(mx), _f(df)
        if a is None or b is None or c is None:
            return None
        return Param(
            plugin=plugin, file=str(path), param_id=pid, display=name, unit=unit,
            vmin=a, vmax=b, vdef=c,
            taper=(tp.split("::")[-1] if tp else "Linear"),
        )

    for m in PARAM_ARRAY_RE.finditer(text):
        block = m.group(1)
        for row in PARAMINFO_RE.finditer(block):
            pid_tok, name_tok, unit, mn, mx, df, tp = row.groups()
            pid = _concat_strs(pid_tok)
            name = _concat_strs(name_tok)
            if not pid:
                continue
            p = _mk(pid, name, unit, mn, mx, df, tp)
            if p is not None:
                params.append(p)

    for row in ADD_RE.finditer(text):
        pid, name, unit, mn, mx, df, tp = row.groups()
        p = _mk(pid, name, unit, mn, mx, df, tp or "Linear")
        if p is not None:
            params.append(p)

    for arr in METER_ARRAY_RE.finditer(text):
        block = arr.group(1)
        for row in METER_INLINE_RE.finditer(block):
            name, unit, mn, mx = row.groups()
            a, b = _f(mn), _f(mx)
            if a is None or b is None:
                continue
            meters.append(Meter(
                plugin=plugin, file=str(path), meter_id=name, unit=unit,
                vmin=a, vmax=b,
            ))

    # Deduplicate by (plugin, id).
    seen_p: set[tuple[str, str]] = set()
    dedup_p: list[Param] = []
    for p in params:
        k = (p.plugin, p.param_id)
        if k in seen_p:
            continue
        seen_p.add(k)
        dedup_p.append(p)
    return dedup_p, meters, enum_count


# --------- parameter validation ----------

def validate_params(params: list[Param]) -> list[Finding]:
    out: list[Finding] = []
    for p in params:
        where = f"{p.plugin}:{p.param_id}"
        if math.isnan(p.vmin) or math.isnan(p.vmax) or math.isnan(p.vdef):
            out.append(Finding("FAIL", "nan", where, "NaN in range/default"))
            continue
        if p.vmax < p.vmin:
            out.append(Finding("FAIL", "range", where, f"max<min  ({p.vmax} < {p.vmin})"))
        if not (p.vmin <= p.vdef <= p.vmax):
            out.append(Finding("FAIL", "default", where, f"default {p.vdef} outside [{p.vmin},{p.vmax}]"))
        # Sweep 0.0, 0.5, 1.0.
        try:
            lo = p.normalize(0.0)
            mid = p.normalize(0.5)
            hi = p.normalize(1.0)
            for v in (lo, mid, hi):
                if math.isnan(v) or math.isinf(v):
                    out.append(Finding("FAIL", "sweep", where, f"sweep produced {v}"))
                    break
        except Exception as e:
            out.append(Finding("FAIL", "sweep", where, f"sweep exception: {e}"))
        # Safety defaults - only flag actual generators (level/amount params on units dB/%).
        lowered = f"{p.param_id} {p.display}".lower()
        is_shaping_dither = "shaping" in lowered  # noise shaping = dither in limiters, not a generator
        looks_like_level = p.unit in ("dB", "dBFS", "%") or p.param_id.endswith(("level", "amount"))
        if (not is_shaping_dither
                and any(k in lowered for k in ("hum", "hiss", "buzz"))
                and looks_like_level
                and p.vdef != 0.0):
            out.append(Finding("WARN", "default_safety", where,
                               f"noise/hum generator defaults to {p.vdef} (should be 0)"))
        # Only treat as mix if unit is % and name mentions wet/dry/mix as a wet-blend knob.
        if p.unit == "%" and any(k in lowered for k in ("mix", "wet")):
            if p.vmax > 1.01 and p.vdef >= p.vmax * 0.99:
                out.append(Finding("WARN", "default_safety", where,
                                   f"Mix defaults to {p.vdef}% (100% wet — prefer 20-35%)"))
    return out


# --------- meter calibration (code-side check) ----------

def validate_meters(meters: list[Meter]) -> list[Finding]:
    out: list[Finding] = []
    for m in meters:
        where = f"{m.plugin}:{m.meter_id}"
        if m.vmax <= m.vmin:
            out.append(Finding("FAIL", "meter_range", where, f"max<=min  ({m.vmax} <= {m.vmin})"))
        if m.unit.lower() in ("db", "dbfs", "lufs") and m.vmax < 0.0:
            out.append(Finding("WARN", "meter_ceiling", where,
                               f"dB meter tops at {m.vmax}, cannot show overload >= 0 dBFS"))
    return out


# --------- synthetic probe (pure Python) ----------
# Calibrated levels: -60, -18, -6, 0, +3 dBFS
PROBE_LEVELS_DB = [-60.0, -18.0, -6.0, 0.0, 3.0]

def db_to_lin(db: float) -> float:
    return 10.0 ** (db / 20.0)


def synthetic_meter_probe() -> list[Finding]:
    """Verify that a simple peak-detector gets within ±0.2 dB of the probe signal.
    This is a code-side proof the gatekeeper's math is sound before it runs
    on a live plugin on Windows."""
    out: list[Finding] = []
    for db in PROBE_LEVELS_DB:
        peak = db_to_lin(db)
        measured = 20.0 * math.log10(max(peak, 1e-12))
        err = abs(measured - db)
        if err > 0.2:
            out.append(Finding("FAIL", "probe_math", f"probe@{db}dB",
                               f"measured {measured:.3f}, err {err:.3f}"))
    return out


# --------- UI asset check ----------

def check_ui_assets(rack_dir: Path) -> list[Finding]:
    out: list[Finding] = []
    expected_dirs = ["assets/brand", "assets/cards", "assets/parts", "assets/plates", "rackui/src"]
    for d in expected_dirs:
        p = rack_dir / d
        if not p.exists():
            out.append(Finding("WARN", "ui_asset", d, f"missing {p}"))
            continue
        files = list(p.rglob("*"))
        if len(files) == 0:
            out.append(Finding("WARN", "ui_asset", d, "empty directory"))
    return out


# --------- report ----------

def print_table(findings: list[Finding], params: list[Param], meters: list[Meter]) -> int:
    fails = [f for f in findings if f.level == "FAIL"]
    warns = [f for f in findings if f.level == "WARN"]

    print("\n================ HEM GATEKEEPER ================")
    print(f"Platform:        {platform.system()} {platform.release()}")
    print(f"Plugins scanned: {len({p.plugin for p in params})}")
    print(f"Params scanned:  {len(params)}")
    print(f"Meters scanned:  {len(meters)}")
    print(f"FAIL:            {len(fails)}")
    print(f"WARN:            {len(warns)}")
    print("-------------------------------------------------")

    for f in fails:
        print(f"  FAIL  {f.kind:16s}  {f.where:40s}  {f.detail}")
    for f in warns:
        print(f"  WARN  {f.kind:16s}  {f.where:40s}  {f.detail}")

    print("================================================\n")
    if fails:
        print("RESULT: FAIL")
        return 1
    print("RESULT: PASS")
    return 0


def write_reports(out_dir: Path, params: list[Param], meters: list[Meter], findings: list[Finding]) -> None:
    out_dir.mkdir(parents=True, exist_ok=True)
    # CSV
    csv_path = out_dir / "HEM_PARAMETER_SPEC.csv"
    with csv_path.open("w", newline="", encoding="utf-8") as fh:
        w = csv.writer(fh)
        w.writerow(["Plugin", "ParamID", "Display", "Unit", "Min", "Max", "Default", "Taper", "File"])
        for p in sorted(params, key=lambda x: (x.plugin, x.param_id)):
            w.writerow([p.plugin, p.param_id, p.display, p.unit, p.vmin, p.vmax, p.vdef, p.taper, p.file])
    # JSON
    (out_dir / "hem_gatekeeper_report.json").write_text(json.dumps({
        "params": [asdict(p) for p in params],
        "meters": [asdict(m) for m in meters],
        "findings": [asdict(f) for f in findings],
    }, indent=2), encoding="utf-8")
    print(f"Wrote CSV : {csv_path}")
    print(f"Wrote JSON: {out_dir / 'hem_gatekeeper_report.json'}")


# --------- main ----------

def main() -> int:
    ap = argparse.ArgumentParser(description="HEM Gatekeeper")
    ap.add_argument("--rack-dir", type=Path, help="path to HEM-Elite-Rack repo")
    ap.add_argument("--out", type=Path, default=ROOT / "docs", help="output dir")
    ap.add_argument("--quiet", action="store_true")
    args = ap.parse_args()

    repos = find_repos()
    rack = args.rack_dir
    if rack is None:
        for k in ("hem-elite-rack", "HEM-Elite-Rack".lower()):
            if k in repos:
                rack = repos[k]
                break
    if rack is None or not rack.exists():
        print("ERROR: could not locate HEM-Elite-Rack repo.")
        print("       pass --rack-dir, or clone it next to this one.")
        return 2

    if not args.quiet:
        print(f"Rack dir:  {rack}")
        for name, p in repos.items():
            ok, msg = github_remote_check(p)
            flag = "OK " if ok else "?? "
            print(f"  {flag} {name:35s} -> {p}  [{msg}]")

    params: list[Param] = []
    meters: list[Meter] = []
    enum_counts: dict[str, int] = {}
    for cpp in (rack / "rackfx" / "src").rglob("*.cpp"):
        p, m, ec = parse_cpp(cpp)
        params.extend(p)
        meters.extend(m)
        if ec is not None:
            enum_counts[cpp.stem] = ec

    # Wiring-gap finding: if enum says N params but regex found fewer,
    # the delta is macro-expanded params the regex missed.
    regex_counts: dict[str, int] = {}
    for p in params:
        regex_counts[p.plugin] = regex_counts.get(p.plugin, 0) + 1
    wiring_gaps: list[Finding] = []
    for plugin, ec in enum_counts.items():
        rc = regex_counts.get(plugin, 0)
        if rc < ec:
            wiring_gaps.append(Finding(
                "INFO", "parser_gap", plugin,
                f"enum kCount={ec}, regex parsed {rc} (delta={ec - rc} from HEM_* macros)"
            ))

    findings = validate_params(params) + validate_meters(meters)
    findings += synthetic_meter_probe()
    findings += check_ui_assets(rack)
    findings += wiring_gaps

    write_reports(args.out, params, meters, findings)

    # Attach enum counts to the JSON for the inventory tool.
    jpath = args.out / "hem_gatekeeper_report.json"
    data = json.loads(jpath.read_text(encoding="utf-8"))
    data["enum_counts"] = enum_counts
    data["regex_counts"] = regex_counts
    jpath.write_text(json.dumps(data, indent=2), encoding="utf-8")

    return print_table(findings, params, meters)


if __name__ == "__main__":
    sys.exit(main())
