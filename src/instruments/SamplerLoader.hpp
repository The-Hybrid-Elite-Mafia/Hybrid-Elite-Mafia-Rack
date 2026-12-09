#pragma once

#include "instruments/Sampler.hpp"

#include <optional>
#include <string>

namespace hem::instruments {

// High-level WAV -> Sampler loader. Reads a .wav file via WavIo, detects
// the root pitch with YIN when no explicit hint is given, and installs
// the resulting SampleLayer into `sampler`. Returns the installed layer's
// index, or std::nullopt on failure (file missing / unsupported format).
//
// If `rootHzHint` is set, the explicit value wins over YIN detection.
std::optional<std::size_t> loadWavIntoSampler(Sampler& sampler,
                                              const std::string& wavPath,
                                              const std::string& layerName = "",
                                              std::optional<float> rootHzHint = std::nullopt);

} // namespace hem::instruments
