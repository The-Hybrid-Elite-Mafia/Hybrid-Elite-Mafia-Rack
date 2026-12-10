#include "dsp/Yin.hpp"

#include <algorithm>
#include <cmath>

namespace hem::dsp {

void Yin::init(double sampleRate, std::size_t frameSize, float threshold) {
    sampleRate_ = (sampleRate > 0.0) ? sampleRate : 48000.0;
    halfSize_   = frameSize / 2;
    threshold_  = threshold;
    diff_.assign(halfSize_, 0.0f);
    cmndf_.assign(halfSize_, 0.0f);
}

void Yin::setRange(float minHz, float maxHz) noexcept {
    if (minHz > 0.0f) minHz_ = minHz;
    if (maxHz > minHz) maxHz_ = maxHz;
}

float Yin::estimate(const float* frame, std::size_t frameSize) noexcept {
    const std::size_t N = frameSize / 2;
    if (N != halfSize_) return -1.0f;

    // Step 1: difference function.
    for (std::size_t tau = 0; tau < N; ++tau) {
        float sum = 0.0f;
        for (std::size_t j = 0; j < N; ++j) {
            const float d = frame[j] - frame[j + tau];
            sum += d * d;
        }
        diff_[tau] = sum;
    }

    // Step 2: cumulative mean normalized difference.
    cmndf_[0] = 1.0f;
    float running = 0.0f;
    for (std::size_t tau = 1; tau < N; ++tau) {
        running += diff_[tau];
        const float denom = running / static_cast<float>(tau);
        cmndf_[tau] = (denom > 0.0f) ? diff_[tau] / denom : 1.0f;
    }

    // Step 3: absolute threshold search within the requested frequency range.
    const std::size_t tauMin = static_cast<std::size_t>(sampleRate_ / static_cast<double>(maxHz_));
    const std::size_t tauMax = std::min(N - 1,
                                        static_cast<std::size_t>(sampleRate_ / static_cast<double>(minHz_)));
    std::size_t bestTau = 0;
    for (std::size_t tau = std::max<std::size_t>(tauMin, 2); tau < tauMax; ++tau) {
        if (cmndf_[tau] < threshold_) {
            while (tau + 1 < tauMax && cmndf_[tau + 1] < cmndf_[tau]) ++tau;
            bestTau = tau;
            break;
        }
    }

    if (bestTau == 0) {
        // Fall back to absolute minimum within the search range.
        float best = 1e9f;
        for (std::size_t tau = std::max<std::size_t>(tauMin, 2); tau < tauMax; ++tau) {
            if (cmndf_[tau] < best) { best = cmndf_[tau]; bestTau = tau; }
        }
        if (bestTau == 0) { lastConfidence_ = 0.0f; return -1.0f; }
    }

    // Step 4: parabolic interpolation around bestTau.
    double betterTau = static_cast<double>(bestTau);
    if (bestTau > 0 && bestTau + 1 < N) {
        const double s0 = cmndf_[bestTau - 1];
        const double s1 = cmndf_[bestTau];
        const double s2 = cmndf_[bestTau + 1];
        const double denom = 2.0 * (2.0 * s1 - s2 - s0);
        if (std::fabs(denom) > 1e-12) {
            betterTau = static_cast<double>(bestTau) + (s2 - s0) / denom;
        }
    }

    lastConfidence_ = 1.0f - cmndf_[bestTau];
    if (betterTau <= 0.0) return -1.0f;
    return static_cast<float>(sampleRate_ / betterTau);
}

} // namespace hem::dsp
