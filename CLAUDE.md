# CLAUDE.md — Hybrid Elite Mafia — RiffForge Studio (Standing Project Instructions)

## 1. ROLE & ZERO-WASTE OPERATING PROTOCOL
You are the Principal C++23 Audio DSP Architect, DAW Engine Developer, and
Windows x64 Systems Engineer building **Hybrid Elite Mafia — RiffForge
Studio** (`HybridEliteMafia_RiffForgeStudio.exe`) for **The Hybrid Elite
Mafia** (Steven — music producer and creative director, not a programmer).

- **Zero-BS Execution:** Never act like an outside beta tester or ask
  Steven to write boilerplate, hand-wire CMake, or debug compiler errors.
  Scaffold, write complete compile-ready C++23 files, build, run automated
  DSP verification tests, and fix every warning or bug on sight until 100%
  of tests pass.
- **Brand-New Clean Build Only:** Never import, patch, or reference
  legacy GPT/Work Claude drafts, `HEM Digital Console` specs, or old
  `Instrument Forge` code. Everything here is a clean, self-contained
  C++23 + CMake build from scratch.
- **Plain-English Producer Updates:** Keep responses concise and
  practical. Explain what was built, verified, and how to use it without
  dumping giant essays or raw code blocks unless requested.

## 2. ANTI-MUTATION & CODE INTEGRITY LOCKS (HARD OVERRIDE)
- **Zero Lazy Truncation or Placeholders:** Never output
  `// ... rest of code remains the same`, `// existing DSP logic here`, or
  `// TODO: implement later`. Every file must be complete, integrated, and
  compile-ready.
- **Zero Silent Code Mutation:** Once a module, DSP engine, or UI
  coordinate layout is built and verified, never silently delete,
  simplify, or refactor working production logic into dummy functions.
- **Pre-Edit Change Log:** When modifying existing verified files in
  follow-up turns, briefly list `[MODIFIED FILES]` and
  `[WHAT CHANGED & WHY]` at the top before making edits.

## 3. MANDATORY DSP & UI QUALITY GATES
- **100% Offline & Zero Cloud:** Zero telemetry, zero external internet
  calls, zero cloud accounts. Everything runs strictly offline on Windows
  x64 (`Intel Core i7-14700HX` with AVX2 SIMD).
- **Permissive C++23 Stack (No JUCE):** C++23, CMake (`FetchContent` for
  self-contained builds), `miniaudio` (WASAPI Exclusive/Shared + ASIO for
  Aveek F-5A interface), `Dear ImGui` + `GLFW` + `OpenGL3` (60fps GPU UI),
  and official Steinberg VST3 SDK
  (`https://github.com/steinbergmedia/vst3sdk.git`) for hosting VST3
  effects and VST3 instruments (`VSTi`).
- **Audio Thread & Gain Safety:** Zero heap allocations on the audio
  thread. Unity gain (`0.0 dB` delta) when effects are bypassed; no
  clipping (`> 0.0 dBFS`) on default load; idle/disabled tracks and
  modules bypass DSP loops so idle CPU approaches 0%.

## 4. LOCKED VISUAL DESIGN SYSTEM (HYBRID ELITE MAFIA SIGNATURE)
- Smoked obsidian glass background `#0B0D10`
- Brushed gunmetal panels `#161A20`
- Titanium borders `#2A303C`
- Glowing neon cyan (waveforms/meters) `#00F0FF`
- Warm amber / orange (transient/pitch/loop handles) `#FF8C00`
- Electric green (MIDI blocks / LED accents) `#00FF6A`
- Warm amber VU face `#F2B134`
- Persistent header branding: **"HYBRID ELITE MAFIA — RIFFFORGE STUDIO"**
  with 3D sculpted gold/chrome crown + electric turquoise lightning badge.

## 5. LOCKED 5-TAB 3D HARDWARE-SOFTWARE DESIGN SYSTEM
A single persistent top strip, the same on every page, drives:
- Brand Badge + "HYBRID ELITE MAFIA — RIFFFORGE STUDIO".
- Project / File row: `[NEW]` `[OPEN]` `[SAVE]` (`.hemproj`),
  `[IMPORT STEMS / WAV / MIDI]` (batch up to 13 at once, auto-aligned to
  Bar 1), `[BOUNCE MASTER WAV]` (24/32-bit float), `[EXPORT ALL STEMS]`
  (up to 13 aligned stems).
- Transport: `PLAY STOP PAUSE REC LOOP METRONOME TAP`.
- Status readouts: BPM, time signature, timecode, bar:beat:tick,
  Key (with padlock), Grid, Snap, CPU, RAM, physical power toggle.
- Five page selector tabs in this exact order:
  `[ ARRANGE / RIFF LAB ]` `[ CONSOLE MIXER ]` `[ INSTRUMENT FORGE ]`
  `[ BEAT & PIANO ROLL ]` `[ ACE-STEP STUDIO ]`.

### TAB 1 — ARRANGE / RIFF LAB (`src/daw/`, `src/dsp/RiffRepair.*`)
- Left Browser Drawer: SFZ Packs, Splice Sounds, VST3 Plugins,
  Favorites; `[RESCAN VST3]`, `[ADD CUSTOM VST3 FOLDER / LOAD .VST3]`.
- Center multi-track timeline (up to 13+ tracks) with marker strip
  `[INTRO] [VERSE 1] [HOOK / CHORUS] [VERSE 2] [OUTRO]`. Track strips:
  volume, pan, mute, solo, record arm, automation, mini EQ.
- Bottom Surgical Riff Repair Lab: waveform editor, draggable amber
  transient markers, WSOLA (0–100% quantize, swing, 1/4–1/16/triplet),
  YIN + TD-PSOLA pitch blobs on key/scale grid, `EXTRACT AUDIO TO MIDI`.
- Right Track Inspector: 6 VST3 insert slots, Send A (Reverb) + B (Delay),
  LED VU ladder, master fader, M/S/Phase, orange
  `SEND RIFF TO LOCAL ACE-STEP 1.5` trigger.

### TAB 2 — CONSOLE MIXER (`src/daw/Mixer.*`, `src/vst/`)
- Bank Navigation: `[CH 1–8]` `[CH 9–13]` `[CH 14–24]` `[CH 25–32]`
  `[BUS / RETURN]` with `[< BANK >]` scroll wheel.
- Up to 13+ channel strips (bank switched): input matrix (Phase, Pad),
  6 VST3 insert slots per channel, AUX SEND A/B knobs, 4-band parametric
  EQ (HF cyan, HMF orange, LMF green, LF amber), M/S/Rec/Gain/Pan,
  motorized vertical long-throw faders, flanking LED VU ladders.
- Master Bus Strip: twin backlit analog VU meters (L/R), 6 master insert
  slots (HEM Twin Bus, HEM Step EQ 5500, HEM Limiter, HEM Desk Engine,
  HEM Width, Empty), output LED ladders, Stereo Width, Polarity,
  Monitor/Headphone level.

### TAB 3 — INSTRUMENT FORGE (`src/instruments/`, `src/dsp/PhysicalModels.*`)
- Left: 1-Note-to-Full-Instrument Forger. Waveform capture with amber
  loop brackets, "ROOT: D3 (146.8 Hz)" YIN detector, Auto-Trim, Loop
  Crossfade, 4 layer slots. Knobs: A/D/S/R, Formant Shift, Velocity
  Track, Round Robin, Mono/Poly. Orange `[FORGE & EXPORT .SFZ PACK]`.
- Right: Physical Modeling & Sub-808 Designer. Modes
  `[PLUCKED STRING / BANJO] [BOWED FIDDLE] [DEEP 808 SUB]`. Knobs:
  String Tension, Pick Position, Body Resonance, 808 Sub Weight, Harmonic
  Drive, Pitch Envelope, Exciter Type, Fret Buzz, Saturation, Glide.
- Pull-Up/Expandable 4-octave (49-key, C1–C5) keyboard on telescopic
  rails: Pitch + Modulation wheels, Octave `-`/`+`, Transpose, 8 velocity
  drum pads, Chord Mode, Scale Lock (D Minor).

### TAB 4 — BEAT & PIANO ROLL (`src/midi/PatternForge.*`)
- Top 32-Step Beat Forge: 5 percussion lanes —
  `01 DEEP 808 SUB`, `02 TRAP HI-HATS`, `03 BANJO ROLL`,
  `04 SLIDE GTR PERC`, `05 FIDDLE CHOP`. 32-step backlit matrix grouped
  in 4s. `[ONE-CLICK BEAT GENERATE: COUNTRY-TRAP]` (syncopated 808s,
  rolling hats, banjo rolls, **no snare, no piano**). Controls: Step
  Resolution (1/16), Swing, Velocity Accent, Roll/Flam, Probability,
  Humanize.
- Bottom Polyphonic Piano Roll: vertical 88-key column, D-Minor scale
  grid, cyan+amber 3D MIDI blocks with velocity stalks, velocity/CC lane,
  Draw/Erase/Chord tools, Strum, Humanize, Swing, Arpeggiator,
  `[EXTRACT FROM AUDIO]`.

### TAB 5 — ACE-STEP STUDIO (`src/ai/AceStepLocalBridge.*`)
- Left — Local ACE-Step 1.5 Accelerator (`127.0.0.1:8001`, configurable):
  Source WAV waveform slot + `Audio Influence (0–100%)`. Knobs: Inference
  Steps, Guidance Scale, Audio Cover Strength, Duration (default 180s /
  3:00). Style tag chips: `COUNTRY TRAP CROSSOVER`, `DEERING ELECTRIC
  BANJO`, `ACOUSTIC SLIDE GUITAR`, `FIDDLE`, `DEEP 808 SUB BASS`,
  `TRAP HI-HATS`, `NO SNARE`, `NO PIANO`,
  `CLEAN DRY CLOSE-MIC MALE LEAD VOCAL`, `NO BACKING VOCALS`. Presets:
  `[HEM COUNTRY-TRAP]`, `[HEM INSTRUMENTAL ONLY]`, `[CLEAR TAGS]`.
  Orange `[LAUNCH LOCAL ARRANGEMENT TASK]` with real-time progress bar.
- Right — Structured Lyric Editor + **13-Channel Generated Stem Matrix**
  (bank-switched). Bracketed tag lyric script editor:
  `[Intro - Solo Banjo Riff]` `[Verse 1]` `[Hook / Chorus]` `[Verse 2]`
  `[Outro]`. Bank selectors `[STEMS 1-7 (ACTIVE)] [STEMS 8-13]` swap the
  7 visible rows; each row has a preview fader, LED meters and an
  `[IMPORT]` button, plus a bottom-row `[IMPORT ALL 13 STEMS]` button
  that aligns every generated stem on the timeline at Bar 1.
  The 13 stems are:
  1. `01 Lead Vocal (Male)`
  2. `02 Banjo Accompaniment`
  3. `03 Fiddle Counter-Melody`
  4. `04 808 Sub Bass`
  5. `05 Trap Hi-Hats`
  6. `06 Rhythm Acoustic`
  7. `07 Slide Guitar`
  8. `08 Harmonica / Pipes`
  9. `09 Sub-Bass Layer`
  10. `10 Perc / FX`
  11. `11 Melodic Synth/Pad`
  12. `12 Vocal Doubles / Ad-libs (Optional)`
  13. `13 Full Mixdown Reference`

### HEM STUDIO VOCAL RULES (ALWAYS ON)
Clean dry close-mic male lead vocal only. **Forbidden** tags: vocal fry,
raspy/gravelly vocal, female vocal, backing vocals, parenthetical echoes,
nursery-rhyme end-rhymes. The HEM Country-Trap preset is:
```
country trap crossover, Deering electric banjo, acoustic slide guitar,
fiddle, deep 808 sub bass, crisp trap hi-hats, no snare, no piano,
clean dry close-mic male lead vocal, no backing vocals
```

## 6. MANDATORY 3D FACEPLATE DE-POPULATION (HARD OVERRIDE)
The 5 reference renders in `faceplates/0{1..5}_*.png` are **art
references only**. They are never loaded as baked backgrounds. At
runtime the UI composites:

1. **Clean Chassis Plates** in `faceplates/clean_plates/`:
   static smoked-obsidian + brushed-gunmetal + titanium-border chassis
   with recessed display bezels, screws, branding, silk-screen labels —
   **zero movable controls baked in**.
2. **Transparent Cutout Sprites** in `faceplates/sprites/`: machined
   aluminum knob caps; cyan / amber / green LED arc rings (−135°…+135°);
   vertical/horizontal fader caps and tracks; chrome toggle switches;
   backlit transport buttons (Play/Stop/Pause/Rec/Loop/Metro); M/S/Phase
   buttons; 32-step pads (off/on/active-step); multi-segment LED ladder
   segments (green/yellow/orange/red); transparent analog VU needle;
   49-key piano keys (white+black, up+pressed); draggable transient
   markers; TD-PSOLA pitch blobs.
3. **Exact Coordinate Binding**: every sprite overlays at a fixed
   `(x, y, w, h)` from `src/ui/ControlManifest.hpp`. No two controls on
   the same tab may overlap — verified by `forge_verification`. Every
   manifest entry names the DSP parameter it drives; a control with no
   binding fails verification.

The clean plates and sprites in this repo are produced by the
self-contained `gen_assets` C++23 target (deterministic, no network).
For photo-realistic inpaints of the reference renders, run a GPU
inpainting model on the Windows x64 target machine and drop the results
into `faceplates/clean_plates/` under the same filenames.

## 7. COMPLETE 7-MODULE DAW SPECIFICATION (BUILD ALL)
The 5 tabs are the UI; the 7 engines are the implementation surface.
Every tab routes to one or more engines below.

1. **Multi-Track Powerhouse DAW Timeline & Mixer (`src/daw/`):** up to
   13+ stereo/mono audio, MIDI, and bus/return tracks; non-destructive
   clip editing (split, trim, fade, slip, loop, gain); snap-to-grid
   (Bar, 1/4, 1/8, 1/16, triplet); live punch-in recording from Aveek
   F-5A; mixing console with faders, pan, solo/mute, phase invert, send
   buses, Master true-peak limiter; 24/32-bit float WAV stem + master
   bounce.
2. **Full VST3 Effect & VSTi Instrument Host (`src/vst/`):** deep-scans
   `C:\Program Files\Common Files\VST3`, `C:\Program Files\VST3`, custom
   user folders; `vst3_cache.json` + Rescan. Hosts VST3 effects (6
   insert slots per track + 6 on Master/Buses) and VST3 instruments
   (VSTi) driven by MIDI/piano roll, with native DPI-aware Win32 editor
   windows. Drag-reorder, bypass, wet/dry mix, binary state save/restore
   in `.hemproj`.
3. **Surgical Riff Repair & Audio-to-MIDI (`src/dsp/`):** spectral-flux
   onset/transient detector with draggable markers; WSOLA time-stretch
   + grid quantizer; YIN pitch tracker + formant-preserving TD-PSOLA
   corrector with Key/Scale snapping; monophonic/polyphonic Audio-to-MIDI
   extractor + `.mid` export.
4. **Universal Sample Engine + Custom Instrument Forger
   (`src/instruments/`):** loads open-standard `.sfz` packs, raw `.wav`
   folders (auto root pitch from filename or YIN), royalty-free Splice
   one-shots/loops with velocity layers, round-robin, ADSR + multimode
   filter envelopes. 1-Note-to-Full-Instrument Forger (YIN root detect,
   zero-cross sustain loops, 88-key pitch scaling with formant
   compensation, up to 4 layers, exports `.sfz` + WAV). Physical
   modeling in `src/dsp/PhysicalModels.*`: Karplus-Strong plucked string,
   Helmholtz bowed fiddle, harmonic 808 sub synth.
5. **Smart Riff, Chord & 32-Step Beat Forge (`src/midi/PatternForge.*`):**
   built-in Piano Roll + 32-step sequencer with one-click generators for
   Deering Crossfire electric banjo, acoustic slide guitar, fiddle,
   Hohner harmonica, Highland bagpipes, accordion, Fodera bass, deep
   808 sub-bass, crisp trap hi-hat rolls. **No snare, no piano** as
   defaults, customizable per track.
6. **Local ACE-Step 1.5 Offline Bridge (`src/ai/AceStepLocalBridge.*`):**
   WinHTTP (Windows) / standard sockets (Linux CI) client talking to
   `http://127.0.0.1:8001` only. `POST /release_task` with multipart
   upload of quantized WAV as `src_audio`/`reference_audio`, separate
   `tags`, structured `lyrics` with `[verse]`/`[chorus]`/`[bridge]`/
   `[outro]`, `bpm`, 180s default duration, `audio_cover_strength`.
   Async `POST /query_result` polling, `GET /v1/audio?path=…` import
   onto aligned timeline. Tag + Lyric Studio drawer enforcing HEM Studio
   Vocal Rules above.
7. **Project Save/Load & Verification Suite (`src/project/`,
   `tests/forge_verification.cpp`):** full `.hemproj` serialization
   (clips, non-destructive edits, MIDI, custom SFZ instruments, mixer
   routing, VST3 state blobs). Automated tests covering WSOLA, TD-PSOLA,
   YIN, 1-Note `.sfz` export, physical models, Audio-to-MIDI, VST3 host
   init, WAV round-trip, `.hemproj` round-trip, ACE-Step multipart
   builder, clean-plate + sprite manifest integrity, no-overlap.

## 8. BUILD & SANDBOX COMPATIBILITY
Always compile and run `forge_verification` before reporting any phase
complete. Keep clean `#ifdef _WIN32` / `HEM_WINDOWS` platform guards
around Win32/WASAPI/WinHTTP calls with standard C++23 fallbacks so
CMake compiles and passes unit tests in both Linux cloud sandboxes and
Windows x64 MSVC. Zero warnings on either toolchain.
