#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace hem::project {

// Deinterleaved float32 audio with associated metadata.
struct WavBuffer {
    int                             sampleRate  = 48000;
    int                             numChannels = 1;
    std::vector<std::vector<float>> channels;    // channels[c][frame]
    std::int64_t numFrames() const noexcept {
        return channels.empty() ? 0 : static_cast<std::int64_t>(channels[0].size());
    }
};

enum class WavFormat : int {
    Pcm16   = 1,
    Pcm24   = 2,
    Float32 = 3,
};

// RIFF/WAVE reader. Supports:
//  - format 1 (PCM) with 16- or 24-bit samples
//  - format 3 (IEEE float) with 32-bit samples
// Returns an empty buffer on failure (numChannels=0).
WavBuffer readWav(const std::string& path);

// RIFF/WAVE writer. Uses little-endian layout, channel-interleaved.
bool writeWav(const std::string& path, const WavBuffer& buf, WavFormat fmt = WavFormat::Float32);

// Encode a WavBuffer to in-memory RIFF/WAVE bytes (same layout writeWav
// puts on disk). Returns an empty vector if the buffer is malformed. Used
// for the ACE-Step multipart upload, which needs the WAV as bytes.
std::vector<std::uint8_t> buildWavBytes(const WavBuffer& buf, WavFormat fmt = WavFormat::Float32);

} // namespace hem::project
