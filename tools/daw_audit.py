#!/usr/bin/env python3
# HEM DAW AUDIT - detect every installed Windows DAW, inspect its VST3 scan
# paths and blacklists, install HEM VST3s into C:/Program Files/Common Files/VST3,
# and run pluginval against every HEM bundle it finds.
# Safe to run on Linux: all Windows-only paths are skipped with INFO notes.
# Run:  python tools/daw_audit.py
# Exit code 0 = PASS, non-zero = FAIL.

from __future__ import annotations

import argparse
import csv
import json
import os
import platform
import shutil
import subprocess
import sys
from dataclasses import dataclass, asdict, field
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent

IS_WINDOWS = platform.system() == "Windows"

# Default VST3 install target.
GLOBAL_VST3 = Path(r"C:/Program Files/Common Files/VST3") if IS_WINDOWS else None

# Candidate roots we'll scan for HEM-built .vst3 bundles.
BUILD_HINTS = [
    "build", "builds", "out", "cmake-build-release", "x64/Release", "Release",
]

# Known Windows DAW signatures we inspect.
DAW_PROFILES = {
    "FL Studio": {
        "install_globs": [
            r"C:/Program Files/Image-Line/FL Studio *",
            r"C:/Program Files/Image-Line/FL Studio */FL64.exe",
        ],
        "scan_paths_hint": [
            r"C:/Program Files/Common Files/VST3",
            r"C:/Program Files/VstPlugins",
        ],
        "blacklist_glob": r"%APPDATA%/Image-Line/FL Studio */FL Studio/Settings/Plugin database/*.fst",
    },
    "Reaper": {
        "install_globs": [
            r"C:/Program Files/REAPER (x64)/reaper.exe",
            r"C:/Program Files/REAPER/reaper.exe",
        ],
        "scan_paths_hint": [r"C:/Program Files/Common Files/VST3"],
        "blacklist_glob": r"%APPDATA%/REAPER/reaper-vstplugins64.ini",
    },
    "Ableton Live": {
        "install_globs": [
            r"C:/ProgramData/Ableton/Live *",
            r"C:/Program Files/Ableton/Live */Program/Ableton Live *.exe",
        ],
        "scan_paths_hint": [r"C:/Program Files/Common Files/VST3"],
        "blacklist_glob": r"%APPDATA%/Ableton/Live Database/*.db",
    },
    "Cubase": {
        "install_globs": [r"C:/Program Files/Steinberg/Cubase *"],
        "scan_paths_hint": [r"C:/Program Files/Common Files/VST3"],
        "blacklist_glob": r"%APPDATA%/Steinberg/Cubase */Vst3Blacklist.xml",
    },
    "Studio One": {
        "install_globs": [
            r"C:/Program Files/PreSonus/Studio One *",
            r"C:/Program Files/PreSonus/Studio One */Studio One.exe",
        ],
        "scan_paths_hint": [r"C:/Program Files/Common Files/VST3"],
        "blacklist_glob": r"%APPDATA%/PreSonus/Studio One*/plugins.ini",
    },
    "HEM Studio Suite": {
        "install_globs": [
            r"C:/Program Files/HEM/Studio Suite/*.exe",
            r"C:/Program Files/The-Hybrid-Elite-Mafia/*.exe",
            r"C:/Program Files/HEM Digital Console/*.exe",
        ],
        "scan_paths_hint": [r"C:/Program Files/Common Files/VST3"],
        "blacklist_glob": r"%APPDATA%/HEM/*.ini",
    },
}


@dataclass
class DawEntry:
    name: str
    installed: bool
    exe: str = ""
    scan_paths: list[str] = field(default_factory=list)
    blacklist_entries: list[str] = field(default_factory=list)


@dataclass
class Vst3Entry:
    bundle: str
    path: str
    installed_global: bool
    pluginval_ok: bool | None = None
    pluginval_note: str = ""


@dataclass
class Finding:
    level: str
    kind: str
    where: str
    detail: str


def expand_env(p: str) -> Path:
    return Path(os.path.expandvars(p))


def find_dawps() -> list[DawEntry]:
    out: list[DawEntry] = []
    for name, prof in DAW_PROFILES.items():
        e = DawEntry(name=name, installed=False)
        if not IS_WINDOWS:
            out.append(e)
            continue
        for glob in prof["install_globs"]:
            for hit in Path("/").glob(glob.lstrip("/").replace("\\", "/")):
                e.installed = True
                e.exe = str(hit)
                break
            if e.installed:
                break
        if e.installed:
            e.scan_paths = [str(expand_env(s)) for s in prof["scan_paths_hint"]]
            # Blacklist read (best effort - formats vary across DAWs).
            bl_glob = os.path.expandvars(prof["blacklist_glob"])
            for hit in Path("/").glob(bl_glob.lstrip("/").replace("\\", "/")):
                try:
                    txt = hit.read_text(encoding="utf-8", errors="ignore")
                    # Heuristic: anything containing "blacklist" or "disabled" near plugin names.
                    for line in txt.splitlines():
                        if "hem" in line.lower() and ("black" in line.lower() or "disabled" in line.lower()):
                            e.blacklist_entries.append(f"{hit.name}: {line.strip()}")
                except Exception:
                    pass
        out.append(e)
    return out


def find_vst3_bundles() -> list[Path]:
    hits: list[Path] = []
    search_roots = [ROOT, ROOT.parent]
    if IS_WINDOWS:
        search_roots += [
            Path("C:/Users") / os.environ.get("USERNAME", "") / "Documents" / "GitHub",
            Path("D:/GitHub"),
        ]
    for root in search_roots:
        if not root or not root.exists():
            continue
        for hint in BUILD_HINTS:
            for d in root.rglob(hint):
                for bundle in d.rglob("*.vst3"):
                    if bundle.is_dir() or bundle.suffix == ".vst3":
                        hits.append(bundle)
    # Dedup
    uniq: dict[str, Path] = {}
    for h in hits:
        uniq.setdefault(h.name.lower(), h)
    return list(uniq.values())


def install_global(bundle: Path, dest: Path | None, dry_run: bool) -> tuple[bool, str]:
    if not IS_WINDOWS or dest is None:
        return False, "skipped (not Windows)"
    try:
        dest.mkdir(parents=True, exist_ok=True)
        target = dest / bundle.name
        if dry_run:
            return True, f"would install {bundle} -> {target}"
        if target.exists():
            if target.is_dir():
                shutil.rmtree(target)
            else:
                target.unlink()
        if bundle.is_dir():
            shutil.copytree(bundle, target)
        else:
            shutil.copy2(bundle, target)
        return True, f"installed {target}"
    except Exception as e:
        return False, f"install failed: {e}"


def run_pluginval(bundle: Path, strictness: int) -> tuple[bool | None, str]:
    exe = shutil.which("pluginval") or shutil.which("pluginval.exe")
    if exe is None:
        return None, "pluginval not on PATH (install from https://github.com/Tracktion/pluginval/releases)"
    try:
        cmd = [exe, "--strictness-level", str(strictness), "--validate", str(bundle)]
        r = subprocess.run(cmd, capture_output=True, text=True, timeout=600)
        return (r.returncode == 0), r.stdout[-400:] + ("\n[stderr] " + r.stderr[-200:] if r.stderr else "")
    except Exception as e:
        return False, f"pluginval exception: {e}"


def main() -> int:
    ap = argparse.ArgumentParser(description="HEM DAW Audit")
    ap.add_argument("--install", action="store_true", help="Copy HEM VST3 bundles into the global VST3 folder")
    ap.add_argument("--strictness", type=int, default=10, help="pluginval strictness 1-10 (default 10)")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--out", type=Path, default=ROOT / "docs")
    args = ap.parse_args()

    findings: list[Finding] = []

    # 1. DAW discovery.
    daws = find_dawps()
    if not IS_WINDOWS:
        findings.append(Finding("INFO", "platform", "daws",
                                 "running on " + platform.system() + " - Windows DAW scan is a no-op here"))
    installed_count = sum(1 for d in daws if d.installed)

    # 2. VST3 discovery.
    bundles = find_vst3_bundles()
    vst3: list[Vst3Entry] = []
    for b in bundles:
        v = Vst3Entry(bundle=b.name, path=str(b), installed_global=False)
        if args.install and IS_WINDOWS and GLOBAL_VST3 is not None:
            ok, note = install_global(b, GLOBAL_VST3, args.dry_run)
            v.installed_global = ok
            if not ok:
                findings.append(Finding("WARN", "install", b.name, note))
        v.pluginval_ok, v.pluginval_note = run_pluginval(b, args.strictness)
        if v.pluginval_ok is False:
            findings.append(Finding("FAIL", "pluginval", b.name, v.pluginval_note[:200]))
        vst3.append(v)

    if IS_WINDOWS and GLOBAL_VST3 and not GLOBAL_VST3.exists():
        findings.append(Finding("WARN", "vst3_dir", str(GLOBAL_VST3),
                                 "global VST3 folder does not exist"))

    # 3. Report.
    args.out.mkdir(parents=True, exist_ok=True)
    report = {
        "platform": platform.system() + " " + platform.release(),
        "daws": [asdict(d) for d in daws],
        "vst3_bundles": [asdict(v) for v in vst3],
        "findings": [asdict(f) for f in findings],
    }
    (args.out / "hem_daw_audit.json").write_text(json.dumps(report, indent=2), encoding="utf-8")

    # 4. Human table.
    print("\n================ HEM DAW AUDIT ================")
    print(f"Platform:            {platform.system()} {platform.release()}")
    print(f"DAWs detected:       {installed_count}/{len(daws)}")
    print(f"VST3 bundles found:  {len(vst3)}")
    print("-----------------------------------------------")
    for d in daws:
        flag = "OK " if d.installed else "-- "
        print(f"  {flag} {d.name:22s} {d.exe or '(not found)'}")
        for b in d.blacklist_entries:
            print(f"     blacklisted: {b}")
    print("-----------------------------------------------")
    for v in vst3:
        tag = "PASS" if v.pluginval_ok else ("SKIP" if v.pluginval_ok is None else "FAIL")
        print(f"  {tag}  {v.bundle:40s} {v.path}")
    print("-----------------------------------------------")
    fails = [f for f in findings if f.level == "FAIL"]
    warns = [f for f in findings if f.level == "WARN"]
    for f in fails + warns:
        print(f"  {f.level:5s} {f.kind:12s} {f.where:30s}  {f.detail}")
    print("===============================================")
    if fails:
        print("RESULT: FAIL")
        return 1
    print("RESULT: PASS")
    return 0


if __name__ == "__main__":
    sys.exit(main())
