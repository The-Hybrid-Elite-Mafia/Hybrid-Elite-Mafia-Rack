#pragma once

#include "project/WavIo.hpp"

#include <cstdint>
#include <string>

namespace hem::ui   { class ParamBus; class EngineGlue; }
namespace hem::midi { class BeatPattern; }

namespace hem::project {

// Offline bounce. Spins up a fresh AudioIo + its own transport start,
// renders `seconds` of audio pulling from `glue`'s engine instances,
// writes a 24-bit WAV (float32 also available via `fmt`). Returns true
// on success.
bool bounceToWav(hem::ui::EngineGlue& glue,
                 hem::ui::ParamBus& bus,
                 const std::string& outPath,
                 double seconds,
                 WavFormat fmt = WavFormat::Float32);

// Bounce each DrumLane separately, one WAV per lane under `outDir`.
// File names: 01_808.wav, 02_hats.wav, 03_banjo.wav, 04_slide.wav,
// 05_fiddle.wav.
bool bounceStemsToDir(hem::ui::EngineGlue& glue,
                      hem::ui::ParamBus& bus,
                      const std::string& outDir,
                      double seconds,
                      WavFormat fmt = WavFormat::Float32);

// Bounce each Timeline track separately as its own stereo WAV file,
// `NN_<track-name>.wav`. Beat-engine lanes are silenced for every pass
// so only each track's own clips end up in its stem. Returns the number
// of stems written. Zero means there were no Timeline tracks.
int bounceTimelineStemsToDir(hem::ui::EngineGlue& glue,
                             hem::ui::ParamBus&   bus,
                             const std::string&   outDir,
                             double               seconds,
                             WavFormat            fmt = WavFormat::Float32);

} // namespace hem::project
