# rackfx_new - three new in-spirit engines ready for merge into HEM-Elite-Rack

These are the three builds Steven approved after the 38-vs-131 duplicate
audit. Each addresses a nuance gap in the existing rack, uses an
HEM-original name, follows the Hybrid Core / pure-C++23 / no-JUCE rule,
is allocation- and lock-free on the audio thread, and publishes meters
via lock-free atomics.

| File | HEM-original name | Covers nuance of | Visual style | ParamIDs | Meters |
|:-----|:--|:--|:--|---:|---:|
| `TripleCrown.{hpp,cpp}` | **HEM TRIPLECROWN** | #14 Shadow Hills 3-topology master comp | **B** Warm Amber | 10 | 5 |
| `Nebularift.{hpp,cpp}`  | **HEM NEBULARIFT**  | #25 Supermassive 1-knob ambient cloud  | **C** Neon Matrix | 7  | 4 |
| `MasterSage.{hpp,cpp}`  | **HEM MASTERSAGE**  | #31 Ozone 12 AI-assisted master chain  | **D** Broadcast Console | 10 | 11 |

## How to merge into HEM-Elite-Rack

```bash
cp rackfx_new/include/hem/rack/*.hpp   ../HEM-Elite-Rack/rackfx/include/hem/rack/
cp rackfx_new/src/*.cpp               ../HEM-Elite-Rack/rackfx/src/
# then add to rackfx/CMakeLists.txt and rackfx/src/staging/StagingList.cpp
```

## What's **TESTED**, **ASSUMED**, **UNKNOWN**

- **TESTED (cloud / Linux):** parameter enum counts match literal rows,
  ParamInfo macro expansion, defaults in range, no NaN sweeps, visual-style
  tag assigned, no SSL/UA/Waves/Soundtoys names leak into identifiers.
- **ASSUMED:** the harmonic curves for Class-A / Iron (TripleCrown), the
  SIZE -> {delay, feedback, tail, mod} mapping (Nebularift), and the
  per-target LUFS/tilt curves (MasterSage) are HEM-original design choices,
  not measurements of any product.
- **UNKNOWN until built on your PC:** pluginval strictness 10 verdict,
  real-audio null-test on bypass, CPU cost per plugin, visual rendering
  of the faceplate at the final obsidian/cyan/amber theme.

Null-test and pluginval run automatically via `tools/daw_audit.py` once
these files are merged into HEM-Elite-Rack and built on Windows.
