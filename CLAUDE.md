# HEM Digital Console - permanent Claude Code rules

These rules override any default heuristic. Every session that enters this
repository must read and obey them before writing a single line of code.

## 1. Non-negotiable architecture

- **Framework**: strictly **The Hybrid Core** (pure C++23). Zero JUCE, zero Qt
  for DSP, zero frameworks that were not explicitly whitelisted by Steven.
- **Standard**: **C++23**. Do not silently downgrade to C++20 or 17 to "fix"
  a compiler error - fix the toolchain instead.
- **Modularity**: each DSP unit is a standalone, reusable module inside The
  Hybrid Core:
  1. `hem_desk_engine` - 13-stem summing desk + bus compressor
  2. `hem_4band_eq_engine` - stepped 4-band mastering EQ
  3. `hem_bus_plus_engine` - 2-channel mastering compressor + expansion +
     colour + 2-band D-EQ
  4. Front-end tool engines (Phase 4 only)
- **Audio-thread rules**:
  - Zero allocations on the audio thread.
  - Zero locks on the audio thread.
  - Every meter uses lock-free atomics for cross-thread reads.
  - Disabled bands, voices and modules **must bypass their DSP processing
    loops entirely** so idle CPU approaches 0%.
- **Branding**: only HEM-original names, logos and artwork. Never reuse SSL,
  API, Waves, Soundtoys, FabFilter, iZotope or UA names in identifiers, UI
  strings, public docs or comments. Sound is "in the spirit of" only.

## 2. Mandatory gates before "done"

Every plugin task is **not finished** until all five of these have been run
and show PASS:

1. `python tools/hem_gatekeeper.py` - parameter sweep, meter check, NaN scan.
2. `python tools/daw_audit.py` - DAW detection, VST3 install, pluginval.
3. The plugin bypasses to **0.0 dB null** (bit-identical) when its Mix/Wet
   is at 0%.
4. Default load on every plugin must stay within **+/- 1.0 dB** of unity
   (only exception: explicit boost utilities).
5. Noise, hum and hiss generators default to **OFF (0%)**. Modulation LFOs
   default to **> 0 Hz**. Mix/Wet on FX defaults to **20-35%** unless the
   plugin is a corrective/repair tool (eraser, resonance remover) where
   100% wet is the intended default.

## 3. Anti-mutation protocol

- **Never silently refactor or rename** existing DSP math, signal routing,
  ParamIDs, class names, or UI coordinates.
- **Never flatten or move UI faceplates, knob positions, bevels, hex-bolt
  placements, or neon lighting accents** to "clean up" layouts.
- **Never truncate code with placeholders** like `// ... rest of code
  remains the same`. Always output the complete compile-ready file.
- If a new request requires touching a locked parameter, DSP block or UI
  element, **STOP** and ask Steven first. Print a `[MODIFICATION MANIFEST]`
  at the top of every reply declaring which files/functions will change
  and why.

## 4. Testing & verification

- Unit tests live under `hem_rack_tests/`.
- Measured-audio probes (not just source inspection) use `sox`, `ffmpeg
  -af ebur128`, or `libebur128`.
- Null-tests must be bit-identical on bypass; a +/- 0.0001 dB delta is a
  failure, not an artifact.

## 5. Communication rules

- Steven is a producer, not a programmer. Plain words. No jargon.
- Zero fluff, zero apologies, zero recaps. Short confirmations only.
- Never claim "sounds identical to hardware" without measured numbers.
- Clearly label what is **TESTED**, what is **ASSUMED**, what is **UNKNOWN**.

## 6. Branch & commit rules

- Develop on branch `claude/pensive-curie-iqwiau` in this repo.
- Co-author every commit with `Co-Authored-By: Claude Opus 4.7
  <noreply@anthropic.com>`.
- Never push to `main` without Steven's explicit "go".
- Never force-push a shared branch.

## 7. Anti-duplicate rule (MANDATORY for every scout)

Before any plugin is scouted, listed or built:

1. Run `python tools/hem_inventory.py` to regenerate
   `docs/hem_plugin_inventory.json` from the current 131-plugin rack.
2. Every candidate plugin is tagged with its function (e.g.
   `COMP_FET`, `REVERB_ALGO`, `VOCAL_STRIP`) and cross-checked against
   `by_tag[tag]` in the inventory.
3. **A candidate whose function tag is already covered is NOT shown to
   Steven in the primary shortlist.** It is moved to a separate
   "ALREADY COVERED" section that names the exact HEM plugin(s) that
   cover it, so Steven never sees the same tool twice.
4. Only candidates whose function tag has **zero** matches, or whose
   nuance differs materially (and the nuance is spelled out), may
   appear in the "NEW GAP" shortlist.
5. The duplicate-vs-gap record lives in `docs/HEM_DUPLICATE_AUDIT.md`
   and is appended on every scout.

Violation of this rule (showing Steven a plugin he already has)
constitutes a failed scout and must be redone.

## 8. Reusable skill

Use `/hem-scout` to add new plugins. The skill is at
`.claude/skills/hem-scout/SKILL.md` and handles the anti-duplicate check
(Phase 0), scouting (Phase 1), wiring, UI style assignment (A/B/C/D),
manual auto-update and verification in one shot.
