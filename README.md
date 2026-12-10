# Hybrid Elite Mafia — RiffForge Studio

`HybridEliteMafia_RiffForgeStudio.exe` — a clean-slate, 100 %-offline
Windows x64 DAW for **The Hybrid Elite Mafia**. C++23, CMake,
`miniaudio` (WASAPI / ASIO), Dear ImGui + GLFW + OpenGL3, Steinberg
VST3 SDK, local ACE-Step 1.5 bridge at `127.0.0.1:8001`. No cloud, no
telemetry, no external accounts.

## Download the Windows build

Go to the **[Releases](../../releases)** tab and grab the most recent
`HybridEliteMafia_RiffForgeStudio-*-win-x64.zip`. Unzip it anywhere,
double-click `HybridEliteMafia_RiffForgeStudio.exe`. No installer. No
dependencies to add. The ZIP ships the EXE, its MSVC runtime DLLs,
and the `faceplates/` chassis & sprite library it draws from.

Builds fire automatically on every push to `main` (Linux pre-check +
Windows x64 MSVC Release); the GitHub Actions tab shows status.

## Alpha scope

- All 5 tabs paint at 1920×1080 (Arrange, Mixer, Instrument Forge,
  Beat & Piano Roll, ACE-Step Studio).
- Transport (Play / Stop / Pause / Rec / Loop / Metronome / Tap).
- Multi-track Timeline: audio clips with mute / solo / pan / gain /
  fades, bounce master WAV, export per-track stems.
- Live input capture from the default input device (Aveek F-5A on
  WASAPI); REC-armed takes auto-commit as a clip when STOP is hit.
- Beat Forge country-trap engine (808 sub, banjo, slide, fiddle,
  trap hats — no snare, no piano).
- Project save/load with sidecar clip WAVs (`.hemproj`).
- Buttons on the top strip (NEW / OPEN / SAVE / IMPORT / BOUNCE /
  EXPORT) all do real work and write files.
- Knobs are click-toggle for Alpha (drag-to-rotate lands in Beta).
- VST3 host engine is real (official Steinberg VST3 SDK, MIT licensed):
  it scans, loads and runs VST3 effects and instruments. It is not yet
  wired to the mixer strips or the plugin browser in the UI.

## What's in the box

```
src/
  core/         AudioBuffer, RingBuffer, SIMD probe, dB helpers
  daw/          Transport, Clip (non-destructive)
  dsp/          FFT, YIN, Onset, WSOLA, TD-PSOLA, Audio-to-MIDI,
                Biquad, ADSR, PhysicalModels (Karplus-Strong banjo,
                Helmholtz bowed fiddle, harmonic 808 sub synth)
  instruments/  Sampler (16-voice, velocity+RR), SFZ r/w,
                OneNoteForger (1-note -> full SFZ instrument)
  midi/         SMF Type-0 writer, PatternForge (32-step beat +
                piano roll + country-trap one-click)
  vst/          VST3 host (scanner + cache, plugin instances, 6-slot
                insert chain, Win32 editor window)
  ai/           AceStepLocalBridge (WinHTTP / POSIX HTTP/1.1 +
                multipart to 127.0.0.1:8001), HEM Vocal Rules
  project/      WavIo (16/24-bit int + f32), HemProject (.hemproj)
  ui/           ControlManifest (497 controls across 5 tabs),
                ParamBus, Renderer, PixelBuffer, HitTest,
                EngineGlue, App (GLFW/ImGui)
  audio/        AudioIo (backend-agnostic processBlock),
                MiniaudioBackend (WASAPI/ALSA/CoreAudio)
  main.cpp      Headless CI render harness OR, when HEM_BUILD_UI=ON,
                the full GLFW+ImGui window

tools/
  MiniPng.hpp       Dependency-free PNG writer (stored deflate)
  MiniPngRead.hpp   Matching reader
  gen_assets.cpp    Runs at build to produce faceplates/{clean_plates,
                    sprites} from the locked design-system palette

tests/
  forge_verification.cpp   110 gates covering every engine, the
                           manifest's no-overlap guarantee and the
                           full UI-runtime + audio pipeline

faceplates/
  01..05_*.png              Art-reference renders (NEVER baked
                            backgrounds)
  clean_plates/             Chassis plates, zero controls baked in
  sprites/                  Transparent knob/fader/button/key assets
```

## Build — Windows x64 (the real target)

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" `
      -DHEM_BUILD_UI=ON -DHEM_BUILD_AUDIO_IO=ON
cmake --build build --config Release
.\build\Release\HybridEliteMafia_RiffForgeStudio.exe
```

The first configure FetchContents GLFW 3.4 and Dear ImGui v1.91.5 —
~20 MB of source, builds once, cached thereafter. Real audio comes
out of the default WASAPI device; the window opens at 1920x1080 with
all 5 tabs live.

## Build — Linux sandbox (CI)

```bash
cmake -S . -B build -G Ninja
cmake --build build -j
./build/forge_verification        # 110 PASS, 0 FAIL
./build/HybridEliteMafia_RiffForgeStudio .   # headless; paints build/snapshots/*.png
```

`HEM_BUILD_UI` defaults OFF here (no display); the binary runs as a
render harness that paints every tab into `build/snapshots/` for
visual inspection.

## Verification gates (110/110)

Each engine ships with its own gate in `tests/forge_verification.cpp`:
WSOLA stretch, YIN pitch, TD-PSOLA formant-preserving shift, Onset,
Audio-to-MIDI + SMF round-trip, Biquad, ADSR, Karplus-Strong, 808 sub,
BowedString, OneNoteForger, Sampler, PatternForge, VST3 host (real fixture plugins),
WAV round-trip, `.hemproj` round-trip, ACE-Step tags + multipart +
mocked transport, ControlManifest shape/no-overlap/every-param-bound,
every sprite + clean plate present at declared size, ParamBus, MiniPng
round-trip, HitTest, EngineGlue sync, AudioIo non-silent output,
Renderer non-blank output per tab.

Any `[FAIL]` fails the build — there is no yellow light here.

## Design-system lock

Smoked obsidian `#0B0D10` · brushed gunmetal `#161A20` · titanium
borders `#2A303C` · neon cyan `#00F0FF` · warm amber `#FF8C00` ·
electric green `#00FF6A` · VU amber `#F2B134`. Canvas 1920x1080.
Every clickable control is bound to a real DSP `ParamId` at a fixed
`(x, y, w, h)`; no two controls on the same tab may overlap, enforced
by `forge_verification`. Faceplate reference renders are **never**
baked — the runtime UI composites clean plates + transparent sprites
at runtime (`src/ui/Renderer.cpp`).

## HEM Studio Vocal Rules (always on, ACE-Step bridge)

Clean dry close-mic male lead vocal only. Forbidden tags are stripped
on send: vocal fry, raspy / gravelly, female vocal, backing vocals,
parenthetical echoes, nursery-rhyme end-rhymes. The HEM Country-Trap
preset:

```
country trap crossover, Deering electric banjo, acoustic slide guitar,
fiddle, deep 808 sub bass, crisp trap hi-hats, no snare, no piano,
clean dry close-mic male lead vocal, no backing vocals
```
