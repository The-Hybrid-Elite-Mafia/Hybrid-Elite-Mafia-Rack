#pragma once

#include "project/WavIo.hpp"

#include <cstdint>
#include <string>

namespace hem::ui   { class ParamBus; class EngineGlue; }

namespace hem::project {

// Offline bounce. Every function here renders on a private engine built
// from a copy of `glue`'s project content, starting from silence at
// timeline position 0. `glue` itself -- its transport, synth voices, beat
// pattern and track mute/solo flags -- is never modified, so a bounce is
// safe while the live audio callback keeps running on it. The metronome
// is never part of a bounce.
//
// Call from the thread that edits `glue` (the UI thread).

// Render `seconds` of the full mix into memory (stereo, project rate).
WavBuffer renderMix(const hem::ui::EngineGlue& glue,
                    const hem::ui::ParamBus&   bus,
                    double                     seconds);

// Render `seconds` of the full mix to `outPath`.
bool bounceToWav(const hem::ui::EngineGlue& glue,
                 const hem::ui::ParamBus&   bus,
                 const std::string&         outPath,
                 double                     seconds,
                 WavFormat                  fmt = WavFormat::Float32);

// Bounce each beat lane separately, one WAV per lane under `outDir`.
// File names: 01_808.wav, 02_hats.wav, 03_banjo.wav, 04_slide.wav,
// 05_fiddle.wav. Each file holds that lane alone: the other lanes and
// every Timeline track are silent in its pass.
bool bounceStemsToDir(const hem::ui::EngineGlue& glue,
                      const hem::ui::ParamBus&   bus,
                      const std::string&         outDir,
                      double                     seconds,
                      WavFormat                  fmt = WavFormat::Float32);

// Bounce each Timeline track separately as its own stereo WAV file,
// `NN_<track-name>.wav`. Beat lanes are silenced for every pass so only
// each track's own clips end up in its stem. Returns the number of stems
// written. Zero means there were no Timeline tracks.
int bounceTimelineStemsToDir(const hem::ui::EngineGlue& glue,
                             const hem::ui::ParamBus&   bus,
                             const std::string&         outDir,
                             double                     seconds,
                             WavFormat                  fmt = WavFormat::Float32);

} // namespace hem::project
