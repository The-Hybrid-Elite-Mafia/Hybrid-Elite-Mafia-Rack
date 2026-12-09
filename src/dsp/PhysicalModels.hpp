#pragma once

#include "dsp/Biquad.hpp"

#include <cstddef>
#include <random>
#include <vector>

namespace hem::dsp {

// -----------------------------------------------------------------------
// Karplus-Strong plucked-string waveguide.
// Tuned for electric/acoustic banjo, Les Paul, slide guitar.
// -----------------------------------------------------------------------
class KarplusStrong {
public:
    void setSampleRate(double sr) noexcept { sampleRate_ = (sr > 0.0) ? sr : 48000.0; }

    // Pluck the string. pitchHz sets the fundamental; brightness in [0..1]
    // controls the damping (higher = brighter), pickPosition in [0..1]
    // shifts the exciter spectrum, tension scales delay-line length.
    void pluck(float pitchHz, float brightness = 0.5f, float pickPosition = 0.5f,
               float tension = 1.0f) noexcept;

    bool  active() const noexcept { return active_; }
    float process() noexcept;
    void  stop() noexcept { active_ = false; writeIdx_ = 0; }

private:
    double             sampleRate_   = 48000.0;
    std::vector<float> line_{};
    std::size_t        writeIdx_     = 0;
    float              damping_      = 0.5f;
    bool               active_       = false;
};

// -----------------------------------------------------------------------
// Helmholtz bowed-string model (simplified). Delay line with a
// non-linear reflection at the bridge; a bow friction function supplies
// slip-stick energy at the contact point. Tuned for fiddle.
// -----------------------------------------------------------------------
class BowedString {
public:
    void setSampleRate(double sr) noexcept { sampleRate_ = (sr > 0.0) ? sr : 48000.0; }

    void bow(float pitchHz, float bowForce = 0.6f, float bowVelocity = 0.5f) noexcept;
    bool active() const noexcept { return active_; }
    float process() noexcept;
    void  stop() noexcept { active_ = false; }

private:
    double             sampleRate_ = 48000.0;
    std::vector<float> upper_{};
    std::vector<float> lower_{};
    std::size_t        nutIdx_     = 0;
    std::size_t        bridgeIdx_  = 0;
    float              bowForce_    = 0.6f;
    float              bowVelocity_ = 0.5f;
    Biquad             bridgeFilter_{};
    bool               active_      = false;
};

// -----------------------------------------------------------------------
// Harmonic 808 sub synthesizer.
// Sine oscillator with pitch envelope (frequency droop), soft-clip
// harmonic drive, and amplitude ADSR-like envelope.
// -----------------------------------------------------------------------
class Sub808 {
public:
    void setSampleRate(double sr) noexcept { sampleRate_ = (sr > 0.0) ? sr : 48000.0; }

    // Trigger an 808 note at `pitchHz` with sub weight (0..1) and drive (0..1).
    void trigger(float pitchHz, float subWeight = 0.8f, float drive = 0.3f,
                 float pitchEnvAmount = 0.5f) noexcept;

    bool  active() const noexcept { return active_; }
    float process() noexcept;
    void  stop() noexcept { active_ = false; }

private:
    double sampleRate_   = 48000.0;
    float  phase_        = 0.0f;
    float  pitchHz_      = 55.0f;
    float  pitchEnv_     = 0.0f;
    float  envAmount_    = 0.5f;
    float  drive_        = 0.3f;
    float  subWeight_    = 0.8f;
    float  amp_          = 0.0f;
    float  ampDecay_     = 0.9999f;
    bool   active_       = false;
};

} // namespace hem::dsp
