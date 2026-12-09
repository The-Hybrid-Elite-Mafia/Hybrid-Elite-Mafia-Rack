#pragma once

#include "core/Platform.hpp"

#include <cstddef>
#include <vector>
#include <span>

namespace hem {

// Deinterleaved float32 multichannel audio buffer.
// One contiguous std::vector<float> backs all channels so the heap is hit
// exactly once per resize(). The audio thread uses channel()/write pointers
// only -- no allocation, no reference counting.
class AudioBuffer {
public:
    AudioBuffer() = default;
    AudioBuffer(int numChannels, int numFrames) { resize(numChannels, numFrames); }

    AudioBuffer(const AudioBuffer&)            = default;
    AudioBuffer(AudioBuffer&&) noexcept        = default;
    AudioBuffer& operator=(const AudioBuffer&) = default;
    AudioBuffer& operator=(AudioBuffer&&) noexcept = default;

    void resize(int numChannels, int numFrames);
    void clear() noexcept;

    int numChannels() const noexcept { return channels_; }
    int numFrames()   const noexcept { return frames_;   }

    float*       channel(int c)       noexcept { return data_.data() + static_cast<std::size_t>(c) * static_cast<std::size_t>(frames_); }
    const float* channel(int c) const noexcept { return data_.data() + static_cast<std::size_t>(c) * static_cast<std::size_t>(frames_); }

    std::span<float>       channelSpan(int c)       noexcept { return {channel(c), static_cast<std::size_t>(frames_)}; }
    std::span<const float> channelSpan(int c) const noexcept { return {channel(c), static_cast<std::size_t>(frames_)}; }

    // Add src * gain into this buffer, channel by channel, up to min(frames).
    // Zero allocations; safe to call on the audio thread.
    void addFrom(const AudioBuffer& src, float gain = 1.0f) noexcept;

    // Replace this buffer's contents with src * gain.
    void copyFrom(const AudioBuffer& src, float gain = 1.0f) noexcept;

    // Multiply the whole buffer by gain (unity if gain == 1.0f).
    void applyGain(float gain) noexcept;

    // Linear fade across the buffer from startGain to endGain.
    void applyGainRamp(float startGain, float endGain) noexcept;

    // Peak absolute sample value across all channels.
    float peakAbs() const noexcept;

    // True-peak-less RMS across the whole buffer (all channels).
    float rms() const noexcept;

private:
    std::vector<float> data_{};
    int                channels_ = 0;
    int                frames_   = 0;
};

} // namespace hem
