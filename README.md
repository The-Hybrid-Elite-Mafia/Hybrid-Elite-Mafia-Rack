# Hybrid-Elite-Mafia-Rack

Umbrella / tooling + documentation repo for the HEM Elite Rack and HEM
Digital Console. This is the one you point `/hem-scout` at.

## What's in here

| Path | Purpose |
|:-----|:--------|
| `tools/hem_gatekeeper.py` | Parameter + meter + UI asset verifier. Zero-token. Run anytime. |
| `tools/daw_audit.py`      | Windows DAW detection, VST3 install, pluginval runner. |
| `tools/build_manual.py`   | Regenerates the master manual from the gatekeeper JSON. |
| `docs/HEM_MASTER_MANUAL.md` | Plain-language owner's manual for every plugin. |
| `docs/HEM_PARAMETER_SPEC.csv` | Every ParamID, every range, every default. |
| `CLAUDE.md`               | Permanent rules every Claude Code session must obey. |
| `.claude/skills/hem-scout/SKILL.md` | The `/hem-scout` reusable skill. |
| `hem_rack_tests/`         | Sanity tests for the gatekeeper. |
| `faceplates/`             | HEM obsidian/cyan/amber UI design tokens. |

## Quick start

```bash
# 1. Verify every parameter, meter and asset.
python tools/hem_gatekeeper.py

# 2. On Windows: detect DAWs, install VST3s, run pluginval strictness 10.
python tools/daw_audit.py --install --strictness 10

# 3. Rebuild the master manual from the fresh gatekeeper JSON.
python tools/build_manual.py
```

## Sibling repos (cloned alongside)

- `HEM-Elite-Rack` - the 131-plugin DSP rack (C++23 on Hybrid Core).
- `HEM-Hybrid-Core-2-Elite` - the pure-C++ Hybrid Core foundation.
- `hem-studio-suite-native` - the HEM Digital Console native app.
- `hem-website` - the HEM landing site (incl. WASM web rack).

## Branding

Strictly original HEM names. "In the spirit of" only. Never reuse SSL,
API, Waves, FabFilter, iZotope, UA or Soundtoys names, logos or art.
