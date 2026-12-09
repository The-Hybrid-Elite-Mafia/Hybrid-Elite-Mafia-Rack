---
name: hem-scout
description: Scout, pick and wire new audio plugins into the HEM Elite Rack with distinct visual sub-styles, auto-update the master manual and parameter CSV, and verify with the gatekeeper and DAW audit. Invoke with /hem-scout <website_or_category>.
allowed-tools: Read, Write, Edit, Grep, Glob, Bash, WebFetch, WebSearch
---

# /hem-scout - the HEM plugin scout

Steven invokes this skill to find new plugins to clone-in-spirit, wire them
into the Elite Rack and auto-update the manual, in **one** pass, with **zero**
manual follow-up.

## Phase 0 - MANDATORY anti-duplicate inventory check (runs BEFORE Phase 1)

Before fetching a single web page or listing a single scouted plugin, the
skill **must**:

1. Run `python tools/hem_inventory.py` to regenerate
   `docs/hem_plugin_inventory.json`.
2. Load the inventory - every existing HEM plugin is tagged with one or
   more function tags (e.g. `COMP_FET`, `REVERB_ALGO`, `VOCAL_STRIP`).
3. For every candidate that Phase 1 pulls from the web, compute its
   function tag and look up `by_tag[tag]` in the inventory.
4. **If the tag is already covered**, do NOT show that candidate in the
   shortlist shown to Steven. Move it to a separate "ALREADY COVERED"
   section instead, naming the exact HEM plugin(s) that cover it.
5. Only candidates whose function tag has **zero** matches in the
   inventory, or whose nuance differs materially (list the nuance),
   may appear in the primary "NEW GAP" shortlist.
6. Append the full duplicate-vs-gap audit to
   `docs/HEM_DUPLICATE_AUDIT.md` for Steven's record.

This is non-negotiable. A `/hem-scout` run that shows Steven a duplicate
has failed Phase 0 and must be re-done before it reaches him.

## Phase 1 - Scout and list

1. If Steven passed a website URL, fetch it with WebFetch and extract the
   plugin list. Otherwise use WebSearch with his category keyword
   (e.g. "best mastering limiters 2026").
2. Group every result into one of six families:
   - **Vocal**
   - **EQ**
   - **Dynamics / Compression**
   - **Saturation / Color**
   - **Spatial / FX**
   - **Mastering / Metering**
3. For each plugin, write a **one-line producer-plain summary**
   (what it does, not how).
4. Print a numbered table and **PAUSE** for Steven's picks (`1, 4, 7`).

## Phase 2 - Build and wire in Hybrid Core style

For every number Steven picks:

1. **Create an original C++23 engine** under
   `rackfx/src/<family>/<HemName>.cpp` and header in
   `rackfx/include/hem/rack/<HemName>.hpp`.
   - **Never copy proprietary DSP code.** Reimplement from acoustic
     first principles.
   - Give it a HEM-original name (mafia / hybrid-brand flavor).
2. **Assign clean sequential ParamIDs** starting at 0 for that plugin.
   Pattern:
   ```cpp
   const ParamInfo kParams[kCount] = {
       {"input",   "Input",   "dB", -24.0f, 24.0f, 0.0f},
       {"amount",  "Amount",  "%",  0.0f, 100.0f, 25.0f},
       {"mix",     "Mix",     "%",  0.0f, 100.0f, 25.0f, Taper::Linear},
       {"output",  "Output",  "dB", -24.0f, 24.0f, 0.0f},
   };
   ```
3. **Wire lock-free atomic meters** for every readout
   (input, output, GR, LUFS, etc.):
   ```cpp
   const hc::fx::MeterInfo kMeters[] = {
       {"IN",  "dBFS", -60.0f, 3.0f},
       {"OUT", "dBFS", -60.0f, 3.0f},
       {"GR",  "dB",   -24.0f, 0.0f},
   };
   ```
4. **Assign a visual sub-style** matched to its role, never making every
   plugin look the same:

### Style A - Blackout Stealth
- **Use for**: EQs, precision mastering tools.
- Matte charcoal titanium chassis, smoked obsidian glass faceplate,
  electric cyan (#00E5FF) indicators, knurled aluminum dials, thin cyan
  edge glow, hex-bolt corners.

### Style B - Warm Amber Tube / Analog
- **Use for**: Compressors, pre-amps, saturation.
- Smoked obsidian glass, brushed bronze/copper trim, warm amber (#FF8C00)
  glow, backlit needle VU meters, cream-painted detents.

### Style C - Neon Matrix / Cyber-Hybrid
- **Use for**: Spatial, reverb, delay, modulation.
- Deep obsidian glass, cyan + violet/magenta accents, animated
  phase/waveform scope, LED halo rings on every encoder.

### Style D - Broadcast Console
- **Use for**: Channel strips, limiters, master meters.
- Industrial gunmetal titanium, 7-segment digital readouts, tri-color
  broadcast meters (green/amber/red), stepped detent dials with hard
  clicks.

5. **Record the chosen style** in the plugin's header as a one-line
   `// VISUAL STYLE: A|B|C|D` tag.

## Phase 3 - Auto-update manual and CSV

1. Re-run the gatekeeper to pick up the new engine:
   ```bash
   python tools/hem_gatekeeper.py
   ```
2. Re-build the manual from the fresh JSON:
   ```bash
   python tools/build_manual.py
   ```
3. Append the new plugin section to `docs/HEM_MASTER_MANUAL.md` (the
   builder regenerates the whole file, so the append is automatic).
4. Append the new plugin rows to `docs/HEM_PARAMETER_SPEC.csv` (same -
   handled by the gatekeeper's writer).

## Phase 4 - Verify before reporting back

Run **both** gates. Report-back is forbidden until both show PASS or a
non-empty fix list:

```bash
python tools/hem_gatekeeper.py
python tools/daw_audit.py          # on Windows: add --install --strictness 10
```

## Phase 5 - Report to Steven

Print:
- the new plugin names and their visual styles
- the exact ParamID count and meter count added
- the line count delta in the manual and CSV
- the gatekeeper and DAW audit PASS/FAIL table

Do **not** ask Steven whether to fix anything the gatekeeper flagged.
Fix it on sight unless it touches a locked DSP/UI block, in which case
raise a `[MODIFICATION MANIFEST]` and pause for his go.
