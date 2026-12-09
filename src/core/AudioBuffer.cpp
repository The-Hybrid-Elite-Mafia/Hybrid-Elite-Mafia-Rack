#include "core/AudioBuffer.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace hem {

void AudioBuffer::resize(int numChannels, int numFrames) {
    if (numChannels < 0) numChannels = 0;
    if (numFrames   < 0) numFrames   = 0;
    channels_ = numChannels;
    frames_   = numFrames;
    data_.assign(static_cast<std::size_t>(channels_) * static_cast<std::size_t>(frames_), 0.0f);
}

void AudioBuffer::clear() noexcept {
    if (data_.empty()) return;
    std::memset(data_.data(), 0, data_.size() * sizeof(float));
}

void AudioBuffer::addFrom(const AudioBuffer& src, float gain) noexcept {
    const int chans  = std::min(channels_, src.channels_);
    const int frames = std::min(frames_,   src.frames_);
    for (int c = 0; c < chans; ++c) {
        float*       HEM_RESTRICT dst = channel(c);
        const float* HEM_RESTRICT s   = src.channel(c);
        for (int i = 0; i < frames; ++i) dst[i] += s[i] * gain;
    }
}

void AudioBuffer::copyFrom(const AudioBuffer& src, float gain) noexcept {
    const int chans  = std::min(channels_, src.channels_);
    const int frames = std::min(frames_,   src.frames_);
    if (gain == 1.0f) {
        for (int c = 0; c < chans; ++c)
            std::memcpy(channel(c), src.channel(c), static_cast<std::size_t>(frames) * sizeof(float));
    } else {
        for (int c = 0; c < chans; ++c) {
            float*       HEM_RESTRICT dst = channel(c);
            const float* HEM_RESTRICT s   = src.channel(c);
            for (int i = 0; i < frames; ++i) dst[i] = s[i] * gain;
        }
    }
    // Zero any channels/frames that src did not cover.
    for (int c = chans; c < channels_; ++c) {
        float* dst = channel(c);
        std::memset(dst, 0, static_cast<std::size_t>(frames_) * sizeof(float));
    }
    for (int c = 0; c < chans; ++c) {
        if (frames < frames_) {
            float* dst = channel(c) + frames;
            std::memset(dst, 0, static_cast<std::size_t>(frames_ - frames) * sizeof(float));
        }
    }
}

void AudioBuffer::applyGain(float gain) noexcept {
    if (gain == 1.0f) return;
    for (int c = 0; c < channels_; ++c) {
        float* HEM_RESTRICT dst = channel(c);
        for (int i = 0; i < frames_; ++i) dst[i] *= gain;
    }
}

void AudioBuffer::applyGainRamp(float startGain, float endGain) noexcept {
    if (frames_ <= 0) return;
    if (startGain == 1.0f && endGain == 1.0f) return;
    const float step = (endGain - startGain) / static_cast<float>(frames_);
    for (int c = 0; c < channels_; ++c) {
        float* HEM_RESTRICT dst = channel(c);
        float g = startGain;
        for (int i = 0; i < frames_; ++i) { dst[i] *= g; g += step; }
    }
}

float AudioBuffer::peakAbs() const noexcept {
    float p = 0.0f;
    for (int c = 0; c < channels_; ++c) {
        const float* HEM_RESTRICT s = channel(c);
        for (int i = 0; i < frames_; ++i) {
            const float a = std::fabs(s[i]);
            if (a > p) p = a;
        }
    }
    return p;
}

float AudioBuffer::rms() const noexcept {
    if (channels_ <= 0 || frames_ <= 0) return 0.0f;
    double acc = 0.0;
    for (int c = 0; c < channels_; ++c) {
        const float* HEM_RESTRICT s = channel(c);
        for (int i = 0; i < frames_; ++i) {
            const double v = static_cast<double>(s[i]);
            acc += v * v;
        }
    }
    const double n = static_cast<double>(channels_) * static_cast<double>(frames_);
    return static_cast<float>(std::sqrt(acc / n));
}

} // namespace hem
