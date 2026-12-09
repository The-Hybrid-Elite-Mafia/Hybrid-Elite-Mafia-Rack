#pragma once

#include "dsp/Window.hpp"
#include "dsp/Yin.hpp"

#include <cstddef>
#include <vector>

namespace hem::dsp {

// Time-Domain Pitch-Synchronous Overlap-Add (TD-PSOLA).
// Shifts pitch by relocating pitch-synchronous grains of the input to
// new pitch marks that match the target pitch, so formants are preserved
// (the vocal tract impulse response per grain is unchanged).
class TdPsola {
public:
    TdPsola() = default;
    explicit TdPsola(double sampleRate) { init(sampleRate); }

    void init(double sampleRate);

    // Shift input mono buffer by `shiftSemitones`. Uses Yin internally to
    // place pitch marks. formantRetain=true keeps grain spectral envelope
    // (default); false stretches grain lengths with the pitch.
    std::vector<float> shift(const float* input, std::size_t numSamples,
                             float shiftSemitones, bool formantRetain = true);

private:
    double sampleRate_ = 48000.0;
    Yin    yin_{};

    std::vector<std::size_t> findPitchMarks(const float* input, std::size_t n,
                                            float& detectedHz);
};

} // namespace hem::dsp
