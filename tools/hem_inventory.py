#!/usr/bin/env python3
# HEM INVENTORY - classify every existing plugin in HEM-Elite-Rack by function,
# so /hem-scout can filter duplicates automatically before showing a shortlist.
#
# Input:   rackfx/src/**.cpp header comments + ParamID shapes from the gatekeeper JSON.
# Output:  docs/HEM_PLUGIN_INVENTORY.md and docs/hem_plugin_inventory.json
#          - one row per plugin, with its FAMILY_TAG for duplicate detection.
# Run:     python tools/hem_inventory.py

from __future__ import annotations
import json
import re
from pathlib import Path
from collections import defaultdict

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
DOCS = ROOT / "docs"
REPORT_JSON = DOCS / "hem_gatekeeper_report.json"
OUT_MD = DOCS / "HEM_PLUGIN_INVENTORY.md"
OUT_JSON = DOCS / "hem_plugin_inventory.json"

# Function tags used for duplicate matching. One plugin can have multiple tags.
TAG_PATTERNS: list[tuple[str, list[str]]] = [
    ("DE_ESSER",            ["de-esser", "de esser", "silencer", "omerta", "tight lips", "sibilan"]),
    ("TRANSIENT_DESIGNER",  ["transient shaper", "transient design", "knockout", "haymaker", "four kings", "hitcontour"]),
    ("LEVELER_RIDER",       ["leveler", "leveling", "level rider", "level pilot", "wheelman", "chauffeur", "vocal rid"]),
    ("PITCH_CORRECT",       ["pitch correction", "noteforge", "made man", "auto-tune", "autotune"]),
    ("PITCH_FORMANT_FX",    ["pitch shifter", "throatshift", "promotion", "little alterboy", "formant", "chipmunk"]),
    ("HARMONIZER",          ["harmoniz", "choirforge", "wiseguys", "harmony voice"]),
    ("VOCODER",             ["vocoder", "informant", "voicecircuit", "vocalsynth"]),
    ("VOCAL_STRIP",         ["vocal strip", "leadsuite", "cla vocals", "nectar", "voicepress", "vpra", "voiceveil"]),
    ("VOCAL_NR",            ["noise reduction", "voiceveil", "voxkit"]),
    ("CHANNEL_STRIP",       ["channel strip", "channelmatrix", "consolecore", "insideman", "emberstrip", "chairman",
                             "strapped", "voxkit", "street team", "mouthpiece"]),
    ("EQ_PARAMETRIC",       ["parametric eq", "elite eq", "parametriceq", "band eq", "tentoes", "fourcorners", "smoothtalker"]),
    ("EQ_DYNAMIC",          ["dynamic eq", "bandmotion", "dynamiceq8"]),
    ("EQ_LINEAR_PHASE",     ["linear phase eq", "straight shooter", "bottom line"]),
    ("EQ_GRAPHIC",          ["graphic eq", "graphicforge", "ten band"]),
    ("EQ_CONSOLE",          ["foundry", "boardroom", "midtown", "chairman", "console eq", "pultec", "silkcontour",
                             "trident", "1073", "scheps"]),
    ("EQ_MS_FIELD",         ["middleman", "sipa", "doublecross", "mid/side", "stereo field"]),
    ("COMP_VCA",            ["vca comp", "mix bond", "mixbond", "busfoundry", "old money", "ssl bus", "g bus", "pro-c"]),
    ("COMP_FET",            ["fet comp", "strikeclamp", "quickdraw", "hitman", "cla-76", "1176"]),
    ("COMP_OPTO",           ["optical comp", "glowlevel", "consigliere", "stone cold", "la-2a"]),
    ("COMP_VARIMU",         ["variable-mu", "slow burn", "lone wolf", "fairchild", "manley"]),
    ("COMP_BUS_MASTER",     ["bus comp", "mix bond", "mixbond", "the don", "shadow hills", "mastering comp"]),
    ("COMP_MULTIBAND",      ["multiband dynamic", "territory", "straight edge", "bandcouncil", "focus bus"]),
    ("COMP_SPECTRAL",       ["impactguide", "spectral comp"]),
    ("LIMITER_MASTER",      ["master limiter", "master_limiter", "pro-l", "l2", "ultra", "fastmoney",
                             "lastword", "sweet sixteen", "bigshot", "highstakes", "topdog", "quickcash",
                             "peakcitadel", "ozone", "big shot"]),
    ("LIMITER_TRUE_PEAK",   ["true peak", "auditor", "peakcitadel"]),
    ("SATURATION_TAPE",     ["tape sat", "reelaura", "reel money", "reelmoney", "j37", "studer", "a800"]),
    ("SATURATION_TUBE",     ["tube sat", "tubepreamp", "tube preamp", "emberstrip", "hothead", "chairman", "culture vulture"]),
    ("SATURATION_COLOR",    ["decapitator", "goldchain", "colorfx", "color fx", "transformer", "preamp sat"]),
    ("LOFI_DEGRADER",       ["lo-fi", "lofi", "mixtape", "cassette", "cratedigger", "shredder", "vinyl", "pawn shop",
                             "pawnshop", "rc-20", "retro color", "bit crush"]),
    ("REVERB_ALGO",         ["reverb", "hemreverb", "bighouse", "chamberplate", "speakeasy", "pro-r", "vintageverb",
                             "supermassive", "valhalla", "verberate"]),
    ("REVERB_CONV",         ["convolution", "fingerprint", "ir reverb"]),
    ("REVERB_SPRING",       ["spring reverb", "coil", "grampian", "636"]),
    ("REVERB_PLATE",        ["plate reverb", "plate"]),
    ("DELAY_TAPE_BBD",      ["tape echo", "bbd", "dead drop", "deaddrop", "backalley", "back alley", "echoboy"]),
    ("DELAY_DIGITAL",       ["digital delay", "stereodelay", "stereo delay", "sixshooter", "six shooter",
                             "echoforge", "h-delay"]),
    ("MODULATION_CHORUS",   ["chorus", "swerve", "motionfield", "hustle", "ensemble"]),
    ("MODULATION_FLANGE",   ["flanger", "swerve"]),
    ("MODULATION_PHASE",    ["phaser", "coldcase", "notch sweep"]),
    ("MODULATION_TREMOLO",  ["tremolo", "hustle", "rotary", "auto filter"]),
    ("MULTIFX_SPACE",       ["depthmatrix", "motionfield", "chain fx"]),
    ("STEREO_IMAGER",       ["stereo imager", "sipa", "image", "doublecross", "microshift", "body double",
                             "bodydouble", "doubler"]),
    ("GUITAR_AMP",          ["guitar amp", "hotwire", "torch", "bottomfeeder", "amp sim", "racket", "pedal"]),
    ("DRUM_TOOL",           ["drum", "drumkey", "heavyhitter", "kingpin", "impactcrown"]),
    ("SUB_BASS_TOOL",       ["sub bass", "808", "subarchitect", "bassbeacon", "bass tightener", "low rider"]),
    ("PIANO_TOOL",          ["piano", "ivories", "grandlarceny"]),
    ("ANALYZER_METER",      ["accountant", "auditor loudness", "witness", "stakeout", "monitorsphere",
                             "detective", "snitch", "livewire", "dpmeter", "ebu r128", "lufs"]),
    ("TUNER",               ["tuner", "snitch"]),
    ("RESONANCE_SUPPRESS",  ["resonanceguard", "soothe", "fixer", "mud dynamic"]),
    ("ROOM_REMOVER",        ["roomeraser", "de-reverb", "dereverb"]),
    ("MONITORING",          ["monitorsphere", "car speaker", "club", "mono check"]),
    ("MASTER_CHAIN",        ["mastercouncil", "master chain", "ozone", "masterdesk", "weiss"]),
    ("UTILITY",             ["clipper", "exciter", "gain utility", "trim", "setup"]),
    ("PANNING_DISTANCE",    ["driveby", "distance", "panning", "safehouse"]),
]


def read_cpp_description(repo_rack: Path, plugin: str, file_hint: str) -> str:
    """Return the first 3 lines of comments at the top of the plugin's cpp file."""
    p = Path(file_hint)
    if not p.exists() and repo_rack:
        p = repo_rack / "rackfx" / "src" / (plugin + ".cpp")
    try:
        lines = p.read_text(encoding="utf-8", errors="ignore").splitlines()[:8]
    except Exception:
        return ""
    desc_lines: list[str] = []
    for ln in lines:
        s = ln.strip()
        if s.startswith("//"):
            s = s.lstrip("/ ")
            if not s.startswith("=") and s:
                desc_lines.append(s)
    return " ".join(desc_lines)[:400]


def classify(plugin: str, description: str, params: list[dict]) -> list[str]:
    hay = (plugin + " " + description + " " + " ".join(p["param_id"] + " " + p["display"] for p in params)).lower()
    tags: list[str] = []
    for tag, keys in TAG_PATTERNS:
        if any(k in hay for k in keys):
            tags.append(tag)
    return tags or ["UNCLASSIFIED"]


def main() -> int:
    if not REPORT_JSON.exists():
        print("ERROR: run tools/hem_gatekeeper.py first")
        return 2
    data = json.loads(REPORT_JSON.read_text(encoding="utf-8"))
    by_plugin: dict[str, list[dict]] = defaultdict(list)
    file_hint: dict[str, str] = {}
    for p in data["params"]:
        by_plugin[p["plugin"]].append(p)
        file_hint[p["plugin"]] = p["file"]

    # Try to locate HEM-Elite-Rack for reading header comments.
    rack = None
    for cand in [
        Path("/home/user/the-hybrid-elite-mafia/hem-elite-rack"),
        Path.home() / "Documents" / "GitHub" / "HEM-Elite-Rack",
        Path("D:/GitHub/HEM-Elite-Rack"),
    ]:
        if cand.exists():
            rack = cand
            break

    inventory: list[dict] = []
    for plugin, plist in by_plugin.items():
        desc = read_cpp_description(rack, plugin, file_hint[plugin]) if rack else ""
        tags = classify(plugin, desc, plist)
        inventory.append({
            "plugin": plugin,
            "description": desc,
            "tags": tags,
            "param_count": len(plist),
        })

    inventory.sort(key=lambda r: (r["tags"][0], r["plugin"]))
    OUT_JSON.write_text(json.dumps({"plugins": inventory}, indent=2), encoding="utf-8")

    # Markdown report grouped by tag.
    by_tag: dict[str, list[dict]] = defaultdict(list)
    for row in inventory:
        for t in row["tags"]:
            by_tag[t].append(row)

    lines: list[str] = []
    lines.append("# HEM Plugin Inventory - function tags for duplicate detection")
    lines.append("")
    lines.append(f"Total plugins indexed: **{len(inventory)}**  ")
    lines.append(f"Distinct function tags: **{len(by_tag)}**")
    lines.append("")
    lines.append("Every `/hem-scout` run reads this file first and refuses to show any")
    lines.append("shortlist item whose target function is already covered by a plugin below.")
    lines.append("")
    for tag in sorted(by_tag):
        lines.append(f"## `{tag}`")
        lines.append("")
        lines.append("| Plugin | Params | One-line |")
        lines.append("|:-------|------:|:---------|")
        seen: set[str] = set()
        for row in sorted(by_tag[tag], key=lambda r: r["plugin"]):
            if row["plugin"] in seen:
                continue
            seen.add(row["plugin"])
            desc = (row["description"] or "").replace("|", "\\|")[:140]
            lines.append(f"| **{row['plugin']}** | {row['param_count']} | {desc} |")
        lines.append("")

    OUT_MD.write_text("\n".join(lines), encoding="utf-8")
    print(f"Wrote {OUT_JSON}")
    print(f"Wrote {OUT_MD}")
    print(f"Plugins: {len(inventory)}   Tags: {len(by_tag)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
