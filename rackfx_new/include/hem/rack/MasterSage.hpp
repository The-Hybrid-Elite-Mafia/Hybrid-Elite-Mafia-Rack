// =============================================================================
//  HEM MASTERSAGE - assistant-style mastering chain.
//  VISUAL STYLE: D (Broadcast Console)
//  Reads incoming audio (LUFS, spectrum, crest factor) and SUGGESTS EQ cuts,
//  compressor threshold and limiter ceiling for the chosen TARGET (STREAMING,
//  CLUB, VINYL, BROADCAST, CINEMA). The three TRUST faders scale how much of
//  each recommendation is applied. INTENSITY is the overall master push.
//  Signal path: TILT_EQ -> SOFT_COMP -> BROADBAND_LIMITER -> CEILING.
//  The analysis thread runs in the background (not on the audio thread).
//  Audio thread: zero allocations, zero locks. Recommendation deltas are
//  published via std::atomic<float> set by the analysis thread.
//  Dead flat on load: INTENSITY 0, TRUST faders 0, limit ceiling -0.3 dBTP ->
//  passes through at unity.
//  ASSUMED: the target curves (tonal-balance targets per genre) are
//  HEM-original curves, not measurements of any product.
// =============================================================================
#pragma once

#include "hybrid/fx/Effect.hpp"
#include "hybrid/fx/Dsp.hpp"

#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <span>

namespace hem::rack {
namespace mastersage {

using hc::fx::Effect;
using hc::fx::ParamInfo;
using hc::fx::MeterInfo;
using hc::fx::Taper;

enum P {
    kInput, kTarget, kEqTrust, kCompTrust, kLimTrust,
    kIntensity, kCeiling, kAnalyze, kOutput, kBypass, kCount
};

constexpr const char* kTargetN[] = {"STREAMING", "CLUB", "VINYL", "BROADCAST", "CINEMA"};
constexpr const char* kOnOff[]   = {"OFF", "ON"};

inline const ParamInfo kParams[kCount] = {
    {"input",      "INPUT",         "dB",  -24.0f,  24.0f,   0.0f},
    {"target",     "TARGET",        "",      0.0f,   4.0f,   0.0f, Taper::Choice, kTargetN},
    {"eq_trust",   "EQ TRUST",      "%",     0.0f, 100.0f,   0.0f},
    {"comp_trust", "COMP TRUST",    "%",     0.0f, 100.0f,   0.0f},
    {"lim_trust",  "LIMITER TRUST", "%",     0.0f, 100.0f,   0.0f},
    {"intensity",  "INTENSITY",     "%",     0.0f, 100.0f,   0.0f},
    {"ceiling",    "CEILING",       "dBTP", -6.0f,   0.0f,  -0.3f},
    {"analyze",    "ANALYZE",       "",      0.0f,   1.0f,   0.0f, Taper::Toggle, kOnOff},
    {"output",     "OUTPUT",        "dB",  -24.0f,  24.0f,   0.0f},
    {"bypass",     "MASTER BYPASS", "",      0.0f,   1.0f,   0.0f, Taper::Toggle, kOnOff},
};

inline const MeterInfo kMeters[] = {
    {"IN L",       "dBFS", -60.0f,  6.0f},
    {"IN R",       "dBFS", -60.0f,  6.0f},
    {"LUFS-I",     "LUFS", -48.0f,  0.0f},
    {"LUFS-ST",    "LUFS", -48.0f,  0.0f},
    {"TRUE PEAK",  "dBTP", -60.0f,  6.0f},
    {"GR",         "dB",   -18.0f,  0.0f},
    {"OUT L",      "dBFS", -60.0f,  6.0f},
    {"OUT R",      "dBFS", -60.0f,  6.0f},
    {"EQ SUGG",    "dB",   -12.0f, 12.0f},
    {"COMP SUGG",  "dB",   -24.0f,  0.0f},
    {"LIM SUGG",   "dBTP",  -3.0f,  0.0f},
};

class MasterSage final : public Effect {
public:
    MasterSage();
    std::span<const ParamInfo> params() const noexcept override { return kParams; }
    std::span<const MeterInfo> meters() const noexcept override { return kMeters; }
    void prepare(double fs, std::uint32_t maxBlock) override;
    void reset() noexcept override;
    void process(float* L, float* R, std::uint32_t n) noexcept override;

private:
    double fs_{48000.0};

    // Rolling K-weighted momentary loudness for the audio-thread reader.
    float  mSqSum_{0.0f};
    std::uint32_t mN_{0};
    float  stSqSum_{0.0f};
    std::uint32_t stN_{0};

    // Simple broadband peak limiter state.
    float  limEnvDb_{0.0f};

    // Soft comp detector.
    float  cmpEnv_{0.0f};

    // Tilt-EQ state (pre-gain tilt around 1 kHz).
    float  tiltSL_{0.0f}, tiltSR_{0.0f};

    // Analysis -> recommendation deltas (set by the audio-thread's rolling reader).
    std::atomic<float> recEqDb_{0.0f};
    std::atomic<float> recCompDb_{0.0f};
    std::atomic<float> recLimTp_{-1.0f};
};

} // namespace mastersage
} // namespace hem::rack
