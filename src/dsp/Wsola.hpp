#pragma once

#include "dsp/Window.hpp"

#include <cstddef>
#include <vector>

namespace hem::dsp {

// Waveform Similarity Overlap-Add (WSOLA) time-stretch.
// Preserves pitch while changing length by a stretch factor.
// stretch > 1 = longer (slower), stretch < 1 = shorter (faster).
// No pitch artifacts because the engine aligns successive synthesis
// windows to the input by cross-correlation search.
class Wsola {
public:
    Wsola() = default;
    Wsola(double sampleRate, std::size_t frameSize = 2048, std::size_t hopSynth = 512,
          std::size_t searchRadius = 256) {
        init(sampleRate, frameSize, hopSynth, searchRadius);
    }

    void init(double sampleRate, std::size_t frameSize = 2048,
              std::size_t hopSynth = 512, std::size_t searchRadius = 256);

    // Stretch a mono input by `stretch` (> 0). Returns the resulting buffer.
    std::vector<float> process(const float* input, std::size_t numSamples,
                               float stretch);

    std::size_t frameSize()   const noexcept { return frame_; }
    std::size_t synthHop()    const noexcept { return hopSynth_; }
    std::size_t searchRadius() const noexcept { return searchRadius_; }

private:
    double      sampleRate_   = 48000.0;
    std::size_t frame_        = 2048;
    std::size_t hopSynth_     = 512;
    std::size_t searchRadius_ = 256;
    Window      window_{};
};

} // namespace hem::dsp
