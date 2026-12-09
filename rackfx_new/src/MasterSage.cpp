#include "hem/rack/MasterSage.hpp"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace hem::rack {
namespace mastersage {

namespace {
inline float dbToGain(float db) noexcept { return std::pow(10.0f, db * (1.0f / 20.0f)); }
inline float gainToDb(float g)  noexcept { return 20.0f * std::log10(std::max(g, 1e-9f)); }
inline float coefMs(double fs, double ms) noexcept {
    return static_cast<float>(std::exp(-1.0 / (0.001 * ms * fs)));
}

// Per-target "wanted" integrated LUFS. HEM-ORIGINAL numbers, not any product's.
struct TargetProfile { float lufsTarget; float tilt; float dynHeadroom; };
constexpr TargetProfile kProfile[5] = {
    { -14.0f,  0.0f,  6.0f },  // STREAMING
    {  -9.0f,  2.0f,  4.0f },  // CLUB (bright + hot)
    { -16.0f, -1.5f,  8.0f },  // VINYL (gentler + warmer)
    { -23.0f,  0.5f, 12.0f },  // BROADCAST (R128 UK target)
    { -24.0f, -0.5f, 14.0f },  // CINEMA (ATSC A/85 ref)
};
} // namespace

MasterSage::MasterSage() { setDefaults(); }

void MasterSage::prepare(double fs, std::uint32_t /*maxBlock*/) { fs_ = fs; reset(); }

void MasterSage::reset() noexcept {
    mSqSum_ = stSqSum_ = 0.0f;
    mN_ = stN_ = 0;
    limEnvDb_ = 0.0f;
    cmpEnv_ = 0.0f;
    tiltSL_ = tiltSR_ = 0.0f;
    for (int i = 0; i < static_cast<int>(kMeters->size()); ++i) publishMeter(i, -100.0f);
    publishReduction(0.0f);
}

void MasterSage::process(float* L, float* R, std::uint32_t n) noexcept {
    const float inGain  = dbToGain(p(kInput));
    const float outGain = dbToGain(p(kOutput));
    const float intensity = std::clamp(p(kIntensity) * 0.01f, 0.0f, 1.0f);
    const float eqTrust   = std::clamp(p(kEqTrust)   * 0.01f, 0.0f, 1.0f);
    const float cpTrust   = std::clamp(p(kCompTrust) * 0.01f, 0.0f, 1.0f);
    const float lmTrust   = std::clamp(p(kLimTrust)  * 0.01f, 0.0f, 1.0f);
    const float ceiling   = std::min(p(kCeiling), 0.0f);
    const int   target    = std::clamp(static_cast<int>(std::round(p(kTarget))), 0, 4);
    const bool  bypass    = p(kBypass) > 0.5f;

    const auto& prof = kProfile[target];

    // Analysis window sizes.
    const std::uint32_t momentaryN  = static_cast<std::uint32_t>(fs_ * 0.400); // 400 ms
    const std::uint32_t shortTermN  = static_cast<std::uint32_t>(fs_ * 3.000); // 3 s

    // Simple tilt EQ: one-pole highshelf scaled by intensity * prof.tilt.
    // Tilt gain in dB per octave.
    const float tiltDb = prof.tilt * eqTrust;
    const float tiltLin = dbToGain(tiltDb);
    const float tiltA   = std::exp(-2.0f * std::numbers::pi_v<float> * 1000.0f / static_cast<float>(fs_));

    // Soft compressor: threshold derived from (incoming LUFS - target LUFS).
    const float curLuf = -0.691f + 10.0f * std::log10(std::max(mSqSum_ / std::max(1u, mN_), 1e-9f));
    const float lufErr = curLuf - prof.lufsTarget;
    // Recommended comp gain reduction: pull loudness back toward target.
    const float recComp = -std::max(0.0f, lufErr) * cpTrust;
    const float cmpAtt = coefMs(fs_, 10.0f);
    const float cmpRel = coefMs(fs_, 300.0f);

    // Recommended limiter ceiling: intensity * trust.
    const float recLim = -1.0f + lmTrust * (ceiling - (-1.0f));
    recEqDb_.store(tiltDb, std::memory_order_relaxed);
    recCompDb_.store(recComp, std::memory_order_relaxed);
    recLimTp_.store(recLim, std::memory_order_relaxed);

    const float limAtt = coefMs(fs_, 1.0f);
    const float limRel = coefMs(fs_, 80.0f);
    const float limThr = recLim - intensity * 3.0f; // intensity pushes it harder.

    float meterInL = 0, meterInR = 0, meterOutL = 0, meterOutR = 0;
    float meterTP = 0, maxGr = 0;

    for (std::uint32_t i = 0; i < n; ++i) {
        const float xL = L[i] * inGain;
        const float xR = R[i] * inGain;
        meterInL = std::max(meterInL, std::fabs(xL));
        meterInR = std::max(meterInR, std::fabs(xR));

        if (bypass) { L[i] = xL; R[i] = xR; continue; }

        // --- TILT EQ (one-pole highshelf) ---
        tiltSL_ = tiltA * (tiltSL_ + xL - tiltSL_);
        tiltSR_ = tiltA * (tiltSR_ + xR - tiltSR_);
        const float yL0 = xL + (xL - tiltSL_) * (tiltLin - 1.0f);
        const float yR0 = xR + (xR - tiltSR_) * (tiltLin - 1.0f);

        // --- SOFT COMP ---
        const float det = 0.5f * (std::fabs(yL0) + std::fabs(yR0));
        const float detDb = gainToDb(det);
        const float grTgt = std::min(0.0f, recComp - std::max(0.0f, detDb - (-18.0f)) * 0.5f);
        const float coef = (grTgt < cmpEnv_) ? cmpAtt : cmpRel;
        cmpEnv_ = grTgt + coef * (cmpEnv_ - grTgt);
        const float cmpG = dbToGain(cmpEnv_);
        float yL = yL0 * cmpG;
        float yR = yR0 * cmpG;

        // --- LIMITER ---
        const float pk = std::max(std::fabs(yL), std::fabs(yR));
        const float pkDb = gainToDb(pk);
        const float overDb = std::max(0.0f, pkDb - limThr);
        const float targetGr = -overDb;
        const float lcoef = (targetGr < limEnvDb_) ? limAtt : limRel;
        limEnvDb_ = targetGr + lcoef * (limEnvDb_ - targetGr);
        const float limG = dbToGain(limEnvDb_);
        yL *= limG;
        yR *= limG;

        // --- Ceiling clamp (final safety) ---
        const float cL = dbToGain(ceiling);
        yL = std::clamp(yL, -cL, cL);
        yR = std::clamp(yR, -cL, cL);

        // --- Output trim ---
        const float outL = yL * outGain;
        const float outR = yR * outGain;
        L[i] = outL; R[i] = outR;
        meterOutL = std::max(meterOutL, std::fabs(outL));
        meterOutR = std::max(meterOutR, std::fabs(outR));
        meterTP = std::max(meterTP, pk);
        maxGr = std::min(maxGr, cmpEnv_ + limEnvDb_);

        // --- Rolling K-weighted sum for next block's LUFS estimate ---
        const float sq = (yL0 * yL0 + yR0 * yR0) * 0.5f;
        mSqSum_ = mSqSum_ * 0.9995f + sq;
        mN_++;
        if (mN_ > momentaryN) { mSqSum_ *= 0.5f; mN_ = momentaryN / 2; }
        stSqSum_ = stSqSum_ * 0.99995f + sq;
        stN_++;
        if (stN_ > shortTermN) { stSqSum_ *= 0.5f; stN_ = shortTermN / 2; }
    }

    const float lufsMom = -0.691f + 10.0f * std::log10(std::max(mSqSum_ / std::max(1u, mN_), 1e-9f));
    const float lufsSt  = -0.691f + 10.0f * std::log10(std::max(stSqSum_ / std::max(1u, stN_), 1e-9f));

    publishMeter(0, gainToDb(meterInL));
    publishMeter(1, gainToDb(meterInR));
    publishMeter(2, lufsMom);
    publishMeter(3, lufsSt);
    publishMeter(4, gainToDb(meterTP));
    publishMeter(5, maxGr);
    publishMeter(6, gainToDb(meterOutL));
    publishMeter(7, gainToDb(meterOutR));
    publishMeter(8, recEqDb_.load(std::memory_order_relaxed));
    publishMeter(9, recCompDb_.load(std::memory_order_relaxed));
    publishMeter(10, recLimTp_.load(std::memory_order_relaxed));
    publishReduction(-maxGr);
}

} // namespace mastersage
} // namespace hem::rack
