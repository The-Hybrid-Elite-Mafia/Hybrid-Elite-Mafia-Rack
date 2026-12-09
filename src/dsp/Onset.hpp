#pragma once

#include "dsp/Fft.hpp"
#include "dsp/Window.hpp"

#include <complex>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace hem::dsp {

// Spectral-flux onset detector.
// Runs an STFT across the input signal and reports frame indices whose
// positive-flux energy jumps above a running median by a user sensitivity.
class Onset {
public:
    Onset() = default;
    Onset(double sampleRate, std::size_t fftSize = 1024, std::size_t hopSize = 256) {
        init(sampleRate, fftSize, hopSize);
    }

    void init(double sampleRate, std::size_t fftSize = 1024, std::size_t hopSize = 256);

    // Scan input signal and return onset positions in sample frames.
    // Sensitivity is the multiplier over the running median (1.5 = default).
    std::vector<std::int64_t> detect(const float* input, std::size_t numSamples,
                                     float sensitivity = 1.5f);

    // Access the computed spectral-flux envelope for the last scan.
    const std::vector<float>& fluxEnvelope() const noexcept { return flux_; }

    std::size_t hopSize() const noexcept { return hop_; }

private:
    double      sampleRate_ = 48000.0;
    std::size_t fftSize_    = 1024;
    std::size_t hop_        = 256;
    Fft         fft_{};
    Window      window_{};

    std::vector<float>                frame_{};
    std::vector<std::complex<float>>  spec_{};
    std::vector<float>                prevMag_{};
    std::vector<float>                flux_{};
};

} // namespace hem::dsp
