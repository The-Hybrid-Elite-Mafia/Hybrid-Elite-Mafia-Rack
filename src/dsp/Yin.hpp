#pragma once

#include <cstddef>
#include <vector>

namespace hem::dsp {

// YIN pitch tracker (de Cheveigne & Kawahara, 2002).
// Allocates working buffers in init(); estimate() runs allocation-free.
class Yin {
public:
    Yin() = default;
    Yin(double sampleRate, std::size_t frameSize, float threshold = 0.15f) {
        init(sampleRate, frameSize, threshold);
    }

    void init(double sampleRate, std::size_t frameSize, float threshold = 0.15f);

    // Returns estimated fundamental in Hz. Returns -1.0f if no pitched
    // signal is detected (confidence below threshold or energy too low).
    // frame.size() must equal frameSize.
    float estimate(const float* frame, std::size_t frameSize) noexcept;

    float lastConfidence() const noexcept { return lastConfidence_; }

    // Minimum/maximum detectable frequencies (default 50 Hz -- 2000 Hz).
    void setRange(float minHz, float maxHz) noexcept;

private:
    double        sampleRate_ = 48000.0;
    std::size_t   halfSize_   = 0;
    float         threshold_  = 0.15f;
    float         minHz_      = 50.0f;
    float         maxHz_      = 2000.0f;
    float         lastConfidence_ = 0.0f;

    std::vector<float> diff_{};
    std::vector<float> cmndf_{};
};

} // namespace hem::dsp
