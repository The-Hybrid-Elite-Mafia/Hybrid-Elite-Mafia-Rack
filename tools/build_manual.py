#!/usr/bin/env python3
# Build docs/HEM_MASTER_MANUAL.md from the gatekeeper JSON report.
# Run AFTER tools/hem_gatekeeper.py.

from __future__ import annotations
import json
from pathlib import Path
from collections import defaultdict

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
DOCS = ROOT / "docs"
REPORT = DOCS / "hem_gatekeeper_report.json"
OUT = DOCS / "HEM_MASTER_MANUAL.md"


# Family by filename path hint.
FAMILY_MAP = {
    "arsenal": "Arsenal - Dynamics / Compression",
    "hideout": "Hideout - Spatial / Reverb / Delay",
    "maxim":   "Maxim - Loudness / Mastering Limiters",
    "staging": "Staging - Channel Strips / Core Mixing",
    "streets": "Streets - Character / Lo-Fi / Pitch",
    "tone":    "Tone - EQs / Preamps / Color",
}
# Fallback for top-level rackfx engines.
TOP_LEVEL_TITLE = "Main Rack Engines"


def family_for(path: str) -> str:
    for k, v in FAMILY_MAP.items():
        if f"/{k}/" in path.replace("\\", "/"):
            return v
    return TOP_LEVEL_TITLE


# Starter sweet-spot heuristics by unit + id.
def sweet_spot(p: dict, context: str) -> str:
    pid = p["param_id"].lower()
    unit = p["unit"]
    df = p["vdef"]
    mn, mx = p["vmin"], p["vmax"]
    if unit == "dB" and "thr" in pid:
        return {
            "Vocals":   "-18 dB",
            "808/Bass": "-14 dB",
            "Acoustic": "-22 dB",
            "Master":   "-9 dB",
        }[context]
    if unit == "dB" and "output" in pid:
        return {
            "Vocals":   "0.0 dB",
            "808/Bass": "0.0 dB",
            "Acoustic": "0.0 dB",
            "Master":   "-0.3 dB",
        }[context]
    if unit == "Hz" and "freq" in pid:
        return {
            "Vocals":   "120 Hz / 3 kHz / 10 kHz",
            "808/Bass": "40 Hz / 80 Hz / 2 kHz",
            "Acoustic": "80 Hz / 1.2 kHz / 8 kHz",
            "Master":   "60 Hz / 300 Hz / 8 kHz",
        }[context]
    if unit == "ms" and "att" in pid:
        return {"Vocals":"8 ms","808/Bass":"25 ms","Acoustic":"15 ms","Master":"30 ms"}[context]
    if unit == "ms" and "rel" in pid:
        return {"Vocals":"120 ms","808/Bass":"180 ms","Acoustic":"150 ms","Master":"250 ms"}[context]
    # default: the shipped default
    return f"{df} {unit}".strip() or f"{df}"


def main() -> None:
    data = json.loads(REPORT.read_text(encoding="utf-8"))
    params = data["params"]
    meters = data["meters"]
    by_plugin: dict[str, list[dict]] = defaultdict(list)
    meters_by_plugin: dict[str, list[dict]] = defaultdict(list)
    plugin_family: dict[str, str] = {}
    for p in params:
        by_plugin[p["plugin"]].append(p)
        plugin_family[p["plugin"]] = family_for(p["file"])
    for m in meters:
        meters_by_plugin[m["plugin"]].append(m)

    # Sort plugins grouped by family.
    families: dict[str, list[str]] = defaultdict(list)
    for plug, fam in plugin_family.items():
        families[fam].append(plug)
    for v in families.values():
        v.sort()

    lines: list[str] = []
    lines.append("# HEM Master Manual")
    lines.append("")
    lines.append("Producer-plain reference for every HEM plugin in the Elite Rack.")
    lines.append("All ParamID numbers, ranges and meter scales below were extracted *directly* from the C++")
    lines.append("source by `tools/hem_gatekeeper.py` - they are the real wiring, not hand-copied.")
    lines.append("")
    lines.append(f"- Plugins documented: **{len(by_plugin)}**")
    lines.append(f"- Parameters documented: **{len(params)}**")
    lines.append(f"- Meters documented: **{len(meters)}**")
    lines.append("")
    lines.append("## Master Signal Chain & Gain Staging")
    lines.append("")
    lines.append("Recommended per-source chain order (top to bottom in your DAW):")
    lines.append("")
    lines.append("1. **Cleanup / noise reduction** (Streets - *Witness*, *Snitch*, *Promotion*)")
    lines.append("2. **Pitch / tuning** (Streets pitch kit, Specialty)")
    lines.append("3. **Subtractive EQ** (Tone - *Elite EQ*, *Cutthroat*, *Middleman*)")
    lines.append("4. **Compression** (Arsenal - *Backbone*, *Knockout*, *IronFist*, *Consigliere*)")
    lines.append("5. **Saturation / tone** (Tone - *GoldChain*, *Hothead*, *Reel Money*)")
    lines.append("6. **Spatial / reverb / delay** (Hideout - *Big House*, *Safe House*, *Dead Drop*)")
    lines.append("7. **Stereo imaging** (Staging - *Stereo Delay*, *Mix Bond*)")
    lines.append("8. **Master limiter / loudness** (Maxim - *Last Word*, *Sweet Sixteen*, *Big Shot*)")
    lines.append("")
    lines.append("Target numbers:")
    lines.append("- Tracking nominal: **-18 dBFS RMS**")
    lines.append("- Streaming master: **-14 LUFS integrated**, **-1.0 dBTP ceiling**")
    lines.append("- Bypass rule: every plugin must null-test to **0.0 dB delta** when its wet/mix is at 0%.")
    lines.append("")

    for fam in sorted(families.keys()):
        lines.append(f"## {fam}")
        lines.append("")
        for plug in families[fam]:
            plist = by_plugin[plug]
            mlist = meters_by_plugin.get(plug, [])
            lines.append(f"### {plug}")
            if plist:
                lines.append("")
                lines.append(f"- ParamID count: **{len(plist)}**, Meters: **{len(mlist)}**")
                lines.append("")
                lines.append("**Dials / Sliders / Switches**")
                lines.append("")
                lines.append("| ParamID | Display | Unit | Min | Max | Default | Taper |")
                lines.append("|--------:|:--------|:-----|----:|----:|--------:|:------|")
                for i, p in enumerate(plist):
                    lines.append(
                        f"| {i} `{p['param_id']}` | {p['display']} | {p['unit'] or '-'} | "
                        f"{p['vmin']} | {p['vmax']} | {p['vdef']} | {p['taper']} |"
                    )
                lines.append("")
            if mlist:
                lines.append("**Meters / LEDs**")
                lines.append("")
                lines.append("| Meter | Unit | Min | Max |")
                lines.append("|:------|:-----|----:|----:|")
                for m in mlist:
                    lines.append(f"| {m['meter_id']} | {m['unit'] or '-'} | {m['vmin']} | {m['vmax']} |")
                lines.append("")
            if plist:
                lines.append("**Producer sweet-spot starting numbers**")
                lines.append("")
                lines.append("| Context | " + " | ".join(p["display"] for p in plist[:4]) + " |")
                lines.append("|:--------|" + "|".join([":-----"] * min(4, len(plist))) + "|")
                for ctx in ("Vocals", "808/Bass", "Acoustic", "Master"):
                    row = [ctx] + [sweet_spot(p, ctx) for p in plist[:4]]
                    lines.append("| " + " | ".join(row) + " |")
                lines.append("")

    lines.append("## Gatekeeper Quick Reference")
    lines.append("")
    lines.append("Run anytime to re-verify every ParamID, meter, UI asset and DAW path:")
    lines.append("")
    lines.append("```")
    lines.append("python tools/hem_gatekeeper.py")
    lines.append("python tools/daw_audit.py            # scan, then (optionally) --install --strictness 10")
    lines.append("```")
    lines.append("")

    OUT.write_text("\n".join(lines), encoding="utf-8")
    print(f"Wrote {OUT}  ({len(lines)} lines)")


if __name__ == "__main__":
    main()
