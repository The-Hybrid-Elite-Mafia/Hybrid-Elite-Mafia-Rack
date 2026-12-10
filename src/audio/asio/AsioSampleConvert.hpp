#pragma once

// Conversion between the engine's 32-bit float samples and the native
// sample formats of an ASIO driver's channel buffers.
//
// Scaling rule for an N-bit integer format: full scale is 2^(N-1).
//   float -> int : round(x * 2^(N-1)), clipped to [-2^(N-1), 2^(N-1) - 1]
//   int -> float : v / 2^(N-1)
// so -1.0 maps to the most negative code, +1.0 clips to the most positive
// code, and every 16- and 24-bit integer survives int -> float -> int
// unchanged. Float formats are copied; on the way out they are limited to
// [-1.0, +1.0]. A NaN never reaches the driver or the engine: it becomes 0.
//
// All functions are real-time safe: no allocation, no locks, no I/O.

#include "audio/asio/AsioAbi.hpp"

#include <cstddef>

namespace hem::audio {

// Bytes one sample occupies in a channel buffer; 0 for a format this host
// does not handle (big-endian and DSD formats, which no Windows PCM driver
// uses).
std::size_t asioBytesPerSample(AsioSampleType type) noexcept;

inline bool asioSampleTypeSupported(AsioSampleType type) noexcept {
    return asioBytesPerSample(type) != 0;
}

// Short human-readable name, e.g. "24-bit integer (packed)".
const char* asioSampleTypeName(AsioSampleType type) noexcept;

// Engine -> driver. Reads `frames` floats from `src` at `srcStride`
// (1 = contiguous, 2 = one channel of interleaved stereo) and writes
// `frames` native samples to `dst`.
void asioFromFloat(AsioSampleType type, const float* src, std::size_t srcStride,
                   void* dst, std::size_t frames) noexcept;

// Driver -> engine. Reads `frames` native samples from `src` and writes
// floats to `dst` at `dstStride`.
void asioToFloat(AsioSampleType type, const void* src,
                 float* dst, std::size_t dstStride, std::size_t frames) noexcept;

} // namespace hem::audio
