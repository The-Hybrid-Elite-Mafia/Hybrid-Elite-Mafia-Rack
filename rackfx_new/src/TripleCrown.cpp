#include "hem/rack/TripleCrown.hpp"

#include <algorithm>
#include <cmath>

namespace hem::rack {
namespace triplecrown {

namespace {
inline float coefMs(double fs, double ms) noexcept {
    return static_cast<float>(std::exp(-1.0 / (0.001 * ms * fs)));
}
inline float dbToGain(float db) noexcept { return std::pow(10.0f, db * (1.0f / 20.0f)); }
inline float gainToDb(float g)  noexcept { return 20.0f * std::log10(std::max(g, 1e-9f)); }

// 1st-order highpass, one-pole-one-zero. For sidechain cleanup only.
inline void hp1(float& state, float& xPrev, float a, float x) noexcept {
    const float y = a * (state + x - xPrev);
    state = y;
    xPrev = x;
}
} // namespace

TripleCrown::TripleCrown() { setDefaults(); }

void TripleCrown::prepare(double fs, std::uint32_t /*maxBlock*/) {
    fs_ = fs;
    reset();
}

void TripleCrown::reset() noexcept {
    envDb_ = 0.0f;
    scHpfL_ = scHpfR_ = 0.0f;
    for (int i = 0; i < static_cast<int>(kMeters->size()); ++i) publishMeter(i, -100.0f);
    publishReduction(0.0f);
}

float TripleCrown::stageDiscrete(float x) const noexcept {
    // Clean VCA: tiny asymmetric soft clip (10 dB ceiling).
    const float t = std::tanh(x * 0.6f) * 1.666f;
    return 0.98f * t + 0.02f * x;
}

float TripleCrown::stageClassA(float x) const noexcept {
    // Single-ended class-A: 2nd-harmonic (even) bias.
    // y = x + k2 * x^2 * sign(x), with gentle clip.
    const float k2 = 0.08f;
    const float a  = x + k2 * x * std::fabs(x);
    return std::tanh(a * 0.9f) * 1.111f;
}

float TripleCrown::stageIron(float x) const noexcept {
    // Output transformer: 3rd-harmonic (odd) + top-end bloom.
    const float k3 = 0.12f;
    const float a  = x - k3 * x * x * x;
    return std::tanh(a * 1.05f) * 0.95f;
}

void TripleCrown::process(float* L, float* R, std::uint32_t n) noexcept {
    const float inGain  = dbToGain(p(kInput));
    const float outGain = dbToGain(p(kOutput));
    const float thr     = p(kThreshold);
    const float ratio   = std::max(1.0f, p(kRatio));
    const float slope   = 1.0f - 1.0f / ratio;
    const float mix     = p(kMix) * 0.01f;
    const int   topo    = static_cast<int>(std::round(p(kTopology)));
    const bool  bypass  = p(kBypass) > 0.5f;
    attC_ = coefMs(fs_, std::max(0.1f, p(kAttack)));
    relC_ = coefMs(fs_, std::max(1.0f, p(kRelease)));

    // Sidechain HPF coefficient.
    const float fc = p(kSidechainHpf);
    const float k  = std::tan(static_cast<float>(M_PI) * fc / static_cast<float>(fs_));
    scHpfA_ = 1.0f / (1.0f + k);

    float meterInL = 0, meterInR = 0, meterOutL = 0, meterOutR = 0, maxGr = 0;

    for (std::uint32_t i = 0; i < n; ++i) {
        const float xL = L[i] * inGain;
        const float xR = R[i] * inGain;
        meterInL = std::max(meterInL, std::fabs(xL));
        meterInR = std::max(meterInR, std::fabs(xR));

        if (bypass) {
            L[i] = xL; R[i] = xR;
            continue;
        }

        // Sidechain detector (RMS-ish via |L|+|R|/2, HP-filtered).
        float xPrev = 0;
        hp1(scHpfL_, xPrev, scHpfA_, xL);
        hp1(scHpfR_, xPrev, scHpfA_, xR);
        const float det = 0.5f * (std::fabs(scHpfL_) + std::fabs(scHpfR_));
        const float detDb = gainToDb(det);

        // Downward compression: gain reduction in dB.
        const float over = std::max(0.0f, detDb - thr);
        const float grTarget = -over * slope;
        const float coef = (grTarget < envDb_) ? attC_ : relC_;
        envDb_ = grTarget + coef * (envDb_ - grTarget);
        const float grLin = dbToGain(envDb_);

        // Apply gain reduction, then topology-specific stage.
        const float yL0 = xL * grLin;
        const float yR0 = xR * grLin;
        float yL, yR;
        switch (topo) {
            case 1:  yL = stageClassA(yL0); yR = stageClassA(yR0); break;
            case 2:  yL = stageIron(yL0);   yR = stageIron(yR0);   break;
            default: yL = stageDiscrete(yL0); yR = stageDiscrete(yR0); break;
        }

        // Dry/wet mix + output trim.
        const float outL = (mix * yL + (1.0f - mix) * xL) * outGain;
        const float outR = (mix * yR + (1.0f - mix) * xR) * outGain;
        L[i] = outL; R[i] = outR;
        meterOutL = std::max(meterOutL, std::fabs(outL));
        meterOutR = std::max(meterOutR, std::fabs(outR));
        maxGr     = std::min(maxGr, envDb_);
    }

    publishMeter(0, gainToDb(meterInL));
    publishMeter(1, gainToDb(meterInR));
    publishMeter(2, maxGr);
    publishMeter(3, gainToDb(meterOutL));
    publishMeter(4, gainToDb(meterOutR));
    publishReduction(-maxGr);
}

} // namespace triplecrown
} // namespace hem::rack
