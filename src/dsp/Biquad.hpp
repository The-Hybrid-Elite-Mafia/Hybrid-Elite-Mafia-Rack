#pragma once

#include <cmath>
#include <numbers>

namespace hem::dsp {

enum class BiquadMode : int { LowPass = 0, HighPass = 1, BandPass = 2, Notch = 3,
                              LowShelf = 4, HighShelf = 5, Peak = 6 };

// RBJ-cookbook biquad filter. Transposed Direct Form II for stability.
class Biquad {
public:
    void setSampleRate(double sr) noexcept {
        sampleRate_ = (sr > 0.0) ? sr : 48000.0;
        recompute();
    }

    void set(BiquadMode mode, float freqHz, float q, float gainDb = 0.0f) noexcept {
        mode_ = mode;
        if (freqHz < 10.0f) freqHz = 10.0f;
        if (freqHz > static_cast<float>(sampleRate_ * 0.45)) freqHz = static_cast<float>(sampleRate_ * 0.45);
        freq_   = freqHz;
        q_      = (q > 0.0001f) ? q : 0.0001f;
        gainDb_ = gainDb;
        recompute();
    }

    void reset() noexcept { z1_ = z2_ = 0.0f; }

    float process(float x) noexcept {
        const float out = b0_ * x + z1_;
        z1_ = b1_ * x - a1_ * out + z2_;
        z2_ = b2_ * x - a2_ * out;
        return out;
    }

private:
    void recompute() noexcept {
        const double twoPi = 2.0 * std::numbers::pi_v<double>;
        const double w0    = twoPi * static_cast<double>(freq_) / sampleRate_;
        const double cosW0 = std::cos(w0);
        const double sinW0 = std::sin(w0);
        const double alpha = sinW0 / (2.0 * static_cast<double>(q_));
        const double A     = std::pow(10.0, static_cast<double>(gainDb_) / 40.0);

        double b0 = 1.0, b1 = 0.0, b2 = 0.0;
        double a0 = 1.0, a1 = 0.0, a2 = 0.0;

        switch (mode_) {
            case BiquadMode::LowPass:
                b0 = (1.0 - cosW0) * 0.5;
                b1 =  1.0 - cosW0;
                b2 = (1.0 - cosW0) * 0.5;
                a0 =  1.0 + alpha;
                a1 = -2.0 * cosW0;
                a2 =  1.0 - alpha;
                break;
            case BiquadMode::HighPass:
                b0 = (1.0 + cosW0) * 0.5;
                b1 = -(1.0 + cosW0);
                b2 = (1.0 + cosW0) * 0.5;
                a0 =  1.0 + alpha;
                a1 = -2.0 * cosW0;
                a2 =  1.0 - alpha;
                break;
            case BiquadMode::BandPass:
                b0 =  alpha;
                b1 =  0.0;
                b2 = -alpha;
                a0 =  1.0 + alpha;
                a1 = -2.0 * cosW0;
                a2 =  1.0 - alpha;
                break;
            case BiquadMode::Notch:
                b0 =  1.0;
                b1 = -2.0 * cosW0;
                b2 =  1.0;
                a0 =  1.0 + alpha;
                a1 = -2.0 * cosW0;
                a2 =  1.0 - alpha;
                break;
            case BiquadMode::LowShelf: {
                const double S = 1.0;
                const double beta = std::sqrt(A) / S;
                const double betaAlpha = 2.0 * std::sqrt(A) * alpha;
                (void)beta;
                b0 =    A * ((A + 1.0) - (A - 1.0) * cosW0 + betaAlpha);
                b1 =  2 * A * ((A - 1.0) - (A + 1.0) * cosW0);
                b2 =    A * ((A + 1.0) - (A - 1.0) * cosW0 - betaAlpha);
                a0 =        (A + 1.0) + (A - 1.0) * cosW0 + betaAlpha;
                a1 = -2 *   ((A - 1.0) + (A + 1.0) * cosW0);
                a2 =        (A + 1.0) + (A - 1.0) * cosW0 - betaAlpha;
                break;
            }
            case BiquadMode::HighShelf: {
                const double betaAlpha = 2.0 * std::sqrt(A) * alpha;
                b0 =    A * ((A + 1.0) + (A - 1.0) * cosW0 + betaAlpha);
                b1 = -2 * A * ((A - 1.0) + (A + 1.0) * cosW0);
                b2 =    A * ((A + 1.0) + (A - 1.0) * cosW0 - betaAlpha);
                a0 =        (A + 1.0) - (A - 1.0) * cosW0 + betaAlpha;
                a1 =  2 *   ((A - 1.0) - (A + 1.0) * cosW0);
                a2 =        (A + 1.0) - (A - 1.0) * cosW0 - betaAlpha;
                break;
            }
            case BiquadMode::Peak: {
                const double alphaA   = alpha * A;
                const double alphaRecA = alpha / A;
                b0 =  1.0 + alphaA;
                b1 = -2.0 * cosW0;
                b2 =  1.0 - alphaA;
                a0 =  1.0 + alphaRecA;
                a1 = -2.0 * cosW0;
                a2 =  1.0 - alphaRecA;
                break;
            }
        }

        b0_ = static_cast<float>(b0 / a0);
        b1_ = static_cast<float>(b1 / a0);
        b2_ = static_cast<float>(b2 / a0);
        a1_ = static_cast<float>(a1 / a0);
        a2_ = static_cast<float>(a2 / a0);
    }

    double     sampleRate_ = 48000.0;
    BiquadMode mode_       = BiquadMode::LowPass;
    float      freq_       = 1000.0f;
    float      q_          = 0.707f;
    float      gainDb_     = 0.0f;
    float      b0_ = 1.0f, b1_ = 0.0f, b2_ = 0.0f, a1_ = 0.0f, a2_ = 0.0f;
    float      z1_ = 0.0f, z2_ = 0.0f;
};

} // namespace hem::dsp
