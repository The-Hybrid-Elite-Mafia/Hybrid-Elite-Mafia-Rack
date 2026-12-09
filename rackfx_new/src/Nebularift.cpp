#include "hem/rack/Nebularift.hpp"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace hem::rack {
namespace nebularift {

namespace {
inline float dbToGain(float db) noexcept { return std::pow(10.0f, db * (1.0f / 20.0f)); }
inline float gainToDb(float g)  noexcept { return 20.0f * std::log10(std::max(g, 1e-9f)); }

// Simple linear interpolation read from a delay line.
inline float readInterp(const std::vector<float>& buf, float readPos) noexcept {
    const auto sz = static_cast<std::int32_t>(buf.size());
    const std::int32_t i0 = static_cast<std::int32_t>(std::floor(readPos));
    const float frac = readPos - static_cast<float>(i0);
    const std::int32_t a = ((i0 % sz) + sz) % sz;
    const std::int32_t b = (a + 1) % sz;
    return buf[a] + frac * (buf[b] - buf[a]);
}
} // namespace

Nebularift::Nebularift() { setDefaults(); }

void Nebularift::prepare(double fs, std::uint32_t /*maxBlock*/) {
    fs_ = fs;
    // Maximum delay = 2 s each side. Enough headroom for SIZE 100%.
    dlySize_ = static_cast<std::uint32_t>(fs_ * 2.0) + 4;
    dlyL_.assign(dlySize_, 0.0f);
    dlyR_.assign(dlySize_, 0.0f);

    // Four tail taps at varying prime-like lengths for a dense tail.
    static constexpr float kTapMs[4] = {211.0f, 307.0f, 457.0f, 613.0f};
    for (int i = 0; i < 4; ++i) {
        tapLen_[i] = static_cast<std::uint32_t>(fs_ * (kTapMs[i] * 0.001f) + 1.0f);
        tap_[i].assign(tapLen_[i] + 4, 0.0f);
    }
    reset();
}

void Nebularift::reset() noexcept {
    std::fill(dlyL_.begin(), dlyL_.end(), 0.0f);
    std::fill(dlyR_.begin(), dlyR_.end(), 0.0f);
    for (auto& t : tap_) std::fill(t.begin(), t.end(), 0.0f);
    tapW_.fill(0);
    tapLp_.fill(0.0f);
    wIdx_ = 0;
    lfo_  = 0.0f;
    hpSL_ = hpSR_ = lpSL_ = lpSR_ = 0.0f;
    for (int i = 0; i < 4; ++i) publishMeter(i, -100.0f);
}

void Nebularift::process(float* L, float* R, std::uint32_t n) noexcept {
    const float inGain  = dbToGain(p(kInput));
    const float outGain = dbToGain(p(kOutput));
    const float mix     = p(kMix) * 0.01f;
    const float size01  = std::clamp(p(kSize) * 0.01f, 0.0f, 1.0f);
    const float color   = std::clamp(p(kColor) * 0.02f, -1.0f, 1.0f); // -1..+1
    const float motion  = std::clamp(p(kMotion) * 0.01f, 0.0f, 1.0f);
    const bool  bypass  = p(kBypass) > 0.5f;

    // SIZE macro mapping.
    const float dlyMs    = 60.0f + size01 * (1500.0f - 60.0f);
    const float feedback = 0.20f + size01 * (0.92f - 0.20f);
    const float tailG    = 0.55f + size01 * 0.40f; // 0.55..0.95
    const float modMs    = 0.0f + size01 * 12.0f;
    const float hpHz     = 120.0f - size01 * (120.0f - 30.0f);
    const float lpHz     = 7000.0f - size01 * (7000.0f - 3500.0f);

    // Simple 1-pole coefficients.
    const float hpA = std::exp(-2.0f * std::numbers::pi_v<float> * hpHz / static_cast<float>(fs_));
    const float lpA = std::exp(-2.0f * std::numbers::pi_v<float> * lpHz / static_cast<float>(fs_));

    // Color tilt: shift the loop EQ brighter or darker.
    const float tiltLo = 1.0f - 0.5f * color;
    const float tiltHi = 1.0f + 0.5f * color;

    const float lfoStep = 2.0f * std::numbers::pi_v<float> * (0.08f + motion * 2.5f) / static_cast<float>(fs_);
    const float modSmp  = modMs * 0.001f * static_cast<float>(fs_);

    float meterInL = 0, meterInR = 0, meterTailL = 0, meterTailR = 0;

    const float dlySmpBase = dlyMs * 0.001f * static_cast<float>(fs_);
    const float dlySmpBaseR = dlySmpBase * 1.17f; // offset for stereo spread
    const int   sz = static_cast<int>(dlySize_);

    for (std::uint32_t i = 0; i < n; ++i) {
        const float xL = L[i] * inGain;
        const float xR = R[i] * inGain;
        meterInL = std::max(meterInL, std::fabs(xL));
        meterInR = std::max(meterInR, std::fabs(xR));

        if (bypass) { L[i] = xL; R[i] = xR; continue; }

        // LFO -> modulated read positions.
        lfo_ += lfoStep;
        if (lfo_ > 2.0f * std::numbers::pi_v<float>) lfo_ -= 2.0f * std::numbers::pi_v<float>;
        const float modL = std::sin(lfo_) * modSmp;
        const float modR = std::cos(lfo_) * modSmp;
        const float rL = static_cast<float>(wIdx_) - (dlySmpBase + modL);
        const float rR = static_cast<float>(wIdx_) - (dlySmpBaseR + modR);
        const float dL = readInterp(dlyL_, rL < 0 ? rL + sz : rL);
        const float dR = readInterp(dlyR_, rR < 0 ? rR + sz : rR);

        // FDN-ish 4-tap tail (orthogonal Hadamard mix).
        const float a = tap_[0][tapW_[0]];
        const float b = tap_[1][tapW_[1]];
        const float c = tap_[2][tapW_[2]];
        const float d = tap_[3][tapW_[3]];
        const float m0 = 0.5f * ( a + b + c + d);
        const float m1 = 0.5f * ( a - b + c - d);
        const float m2 = 0.5f * ( a + b - c - d);
        const float m3 = 0.5f * ( a - b - c + d);

        // Tap LPF for tail damping (brighter/darker via Color).
        const float lpB = lpA * 0.8f + 0.15f; // tweak factor
        tapLp_[0] = tapLp_[0] * lpB + m0 * (1.0f - lpB);
        tapLp_[1] = tapLp_[1] * lpB + m1 * (1.0f - lpB);
        tapLp_[2] = tapLp_[2] * lpB + m2 * (1.0f - lpB);
        tapLp_[3] = tapLp_[3] * lpB + m3 * (1.0f - lpB);
        const float tailL = tapLp_[0] + tapLp_[2];
        const float tailR = tapLp_[1] + tapLp_[3];

        // Feedback injection = delay output + tail feedback.
        float fbL = dL * feedback + tailL * tailG * 0.25f;
        float fbR = dR * feedback + tailR * tailG * 0.25f;

        // Loop filters (HPF + LPF), with Color tilt.
        hpSL_ = hpA * (hpSL_ + fbL * tiltHi);
        hpSR_ = hpA * (hpSR_ + fbR * tiltHi);
        fbL = fbL - hpSL_;
        fbR = fbR - hpSR_;
        lpSL_ = lpSL_ + (1.0f - lpA) * (fbL * tiltLo - lpSL_);
        lpSR_ = lpSR_ + (1.0f - lpA) * (fbR * tiltLo - lpSR_);
        fbL = lpSL_;
        fbR = lpSR_;

        // Write new sample into delays.
        dlyL_[wIdx_] = xL + fbL;
        dlyR_[wIdx_] = xR + fbR;
        wIdx_ = (wIdx_ + 1) % dlySize_;

        // Feed the 4 taps.
        tap_[0][tapW_[0]] = xL + tailL * tailG;
        tap_[1][tapW_[1]] = xR + tailR * tailG;
        tap_[2][tapW_[2]] = dL + tailL * tailG;
        tap_[3][tapW_[3]] = dR + tailR * tailG;
        for (int t = 0; t < 4; ++t) tapW_[t] = (tapW_[t] + 1) % tapLen_[t];

        const float wetL = 0.7f * dL + 0.5f * tailL;
        const float wetR = 0.7f * dR + 0.5f * tailR;
        const float outL = (mix * wetL + (1.0f - mix) * xL) * outGain;
        const float outR = (mix * wetR + (1.0f - mix) * xR) * outGain;
        L[i] = outL;
        R[i] = outR;
        meterTailL = std::max(meterTailL, std::fabs(wetL));
        meterTailR = std::max(meterTailR, std::fabs(wetR));
    }

    publishMeter(0, gainToDb(meterInL));
    publishMeter(1, gainToDb(meterInR));
    publishMeter(2, gainToDb(meterTailL));
    publishMeter(3, gainToDb(meterTailR));
}

} // namespace nebularift
} // namespace hem::rack
