# HEM EARPRINT - Phase 4 planned plugin (concept, not built yet)

**Status:** CONCEPT / MOCKUP ONLY. Not in rackfx source. Flagged here so
nobody confuses it with the existing `MonitorSphere` plugin.

**Concept render:** `docs/mockups/HEM_EARPRINT_concept.jpg`

## Why this is a separate plugin from HEM MONITORSPHERE

| | **HEM MONITORSPHERE** (built, 5 params) | **HEM EARPRINT** (concept only, ~30 params) |
|:--|:--|:--|
| Purpose | Emulates small speakers / cars / phones for translation checks | Binaural reference monitoring with head tracking |
| Signal | Stereo in -> stereo out, mode-based tone shaping | Up to 7.1 surround in -> binaural stereo out |
| Head model | None | Head size, ear-to-ear distance, HRTF per listener |
| Head tracking | None | Optional (external device, 50 Hz default) |
| Scenes | Modes (BYPASS / NEARFIELD / CLUB / CAR / PHONE / MONO) | Scene A / B / C store-and-recall |
| Spread | Fixed per mode | 5 independent spread knobs |
| Correction | None | Per-headphone profile + correction EQ |

These are **different problems**. MonitorSphere answers "how does this mix
play on a crappy speaker?" EarPrint would answer "how does this surround
mix fold down for headphone listening?"

## Build spec (when Steven greenlights Phase 4)

**Visual style:** D (Broadcast Console) - meters, numeric readouts, scene buttons.

**ParamIDs (target ~30):**

| ParamID | Display | Unit | Min | Max | Default | Notes |
|:--|:--|:--|--:|--:|--:|:--|
| `scene`           | Scene        | — | 0 | 2 | 0 | A / B / C recall |
| `input_format`    | Input Format | — | 0 | 3 | 2 | MONO / STEREO / SURROUND / AMBIX |
| `monitor_system`  | Monitor System | — | 0 | 7 | 4 | 5.1 / 7.1 / 9.1 / Atmos / etc. |
| `rotation`        | Rotation     | deg | -180 | 180 | 0 | — |
| `ch_L` ... `ch_Rr` | Channel Levels | dB | -24 | 24 | 0 | 8 per-channel knobs |
| `ch_L_solo` ... `ch_Rr_mute` | S / M | — | 0 | 1 | 0 | 16 toggle buttons |
| `head_tracking_on`| Head Tracking On | — | 0 | 1 | 0 | — |
| `head_track_rate` | Rate         | Hz | 10 | 240 | 50 | — |
| `lock_x`, `lock_y`, `lock_z` | Lock Axes | — | 0 | 1 | 0 | — |
| `head_size`       | Head Size    | cm | 50 | 65 | 57 | — |
| `ear_to_ear`      | Ear to Ear   | cm | 20 | 40 | 30 | — |
| `ambience`        | Ambience     | dB | -24 | 12 | 0 | — |
| `center_trim`     | Center Trim  | dB | -12 | 12 | 0 | — |
| `front_spread`    | Front Spread | deg | 0 | 180 | 60 | — |
| `side_spread`     | Side Spread  | deg | 0 | 180 | 90 | — |
| `rear_spread`     | Rear Spread  | deg | 0 | 180 | 120 | — |
| `headphone_profile` | Headphone Profile | — | 0 | N | 0 | Generic Studio / HD600 / HD800 / etc. |
| `correction_on`   | Correction On | — | 0 | 1 | 1 | — |
| `eq_only`         | EQ Only      | — | 0 | 1 | 0 | — |
| `output_gain_L`, `_R` | Output Gain | dB | -24 | 24 | 0 | — |

**Meters:** per-channel output levels, binaural L/R, head-tracking status.

**Core DSP (research needed):**
- HRTF convolution per channel per ear (needs an HRTF database or synthesis).
- Head-tracker input via MIDI or custom device protocol (OSC?).
- Scene store/recall (not on audio thread).
- Correction EQ per headphone profile (small FIR / parametric bank).

**Latency budget:** HRTF convolution ~5-10 ms typical. Must be declared in
`latency()` so hosts compensate.

**CPU budget estimate:** 7.1 -> binaural with 128-tap HRTFs per ear per
channel ~= 8 ch x 2 ears x 128 taps = 2048 MACs/sample ~= 100 MFLOPS at
48 kHz. Manageable on any modern CPU, but needs SIMD / FFT-based
convolution for efficiency.

**Rough build estimate:** 3-5 days of DSP work + HRTF database licensing or
synthesis + UI binding.

## Decision log

- **2026-12-09:** Steven chose Choice 3 (rename the mockup) after the
  wiring audit found that the screenshot labeled "HEM MONITORSPHERE"
  does not match the existing 5-param plugin in `rackfx/src/staging/
  MonitorSphere.cpp`. The mockup is now filed under **HEM EARPRINT**
  as a Phase-4 concept. MonitorSphere continues untouched.
