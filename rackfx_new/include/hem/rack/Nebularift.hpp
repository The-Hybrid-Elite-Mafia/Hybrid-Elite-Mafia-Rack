// =============================================================================
//  HEM NEBULARIFT - one-knob ambient cloud: huge modulated delay into a decaying tail.
//  VISUAL STYLE: C (Neon Matrix / Cyber-Hybrid)
//  SIZE (0..100 %) drives ALL internal parameters at once:
//      delay time   : 60 ms .. 1500 ms
//      feedback     : 20 % .. 92 %
//      reverb tail  : 1.2 s .. 18 s
//      mod depth    : 0 .. 12 ms
//      hp filter    : 120 Hz .. 30 Hz
//      lp filter    : 7 kHz .. 3.5 kHz
//  COLOR tilts the loop filter bright (+) / dark (-). MOTION scales the mod rate.
//  MIX, INPUT, OUTPUT, BYPASS unchanged.
//  Dead flat on load: SIZE 0, MIX 0, everything at defaults -> silent pass-through.
//  Audio thread: zero allocations, zero locks. Delay lines are prepared() once.
//  ASSUMED: the macro-to-parameter curves (SIZE -> delay/feedback/tail/mod) are
//  HEM-original mappings, not measurements of any product.
// =============================================================================
#pragma once

#include "hybrid/fx/Effect.hpp"
#include "hybrid/fx/Dsp.hpp"

#include <array>
#include <cmath>
#include <cstdint>
#include <span>
#include <vector>

namespace hem::rack {
namespace nebularift {

using hc::fx::Effect;
using hc::fx::ParamInfo;
using hc::fx::MeterInfo;
using hc::fx::Taper;

enum P { kInput, kSize, kColor, kMotion, kMix, kOutput, kBypass, kCount };

constexpr const char* kOnOff[] = {"OFF", "ON"};

inline const ParamInfo kParams[kCount] = {
    {"input",  "INPUT",         "dB", -24.0f,  24.0f,   0.0f},
    {"size",   "SIZE",          "%",    0.0f, 100.0f,   0.0f},
    {"color",  "COLOR",         "",   -50.0f,  50.0f,   0.0f},
    {"motion", "MOTION",        "%",    0.0f, 100.0f,  35.0f},
    {"mix",    "MIX",           "%",    0.0f, 100.0f,  25.0f},
    {"output", "OUTPUT",        "dB", -24.0f,  24.0f,   0.0f},
    {"bypass", "MASTER BYPASS", "",     0.0f,   1.0f,   0.0f, Taper::Toggle, kOnOff},
};

inline const MeterInfo kMeters[] = {
    {"IN L",   "dBFS", -60.0f,  6.0f},
    {"IN R",   "dBFS", -60.0f,  6.0f},
    {"TAIL L", "dBFS", -60.0f,  6.0f},
    {"TAIL R", "dBFS", -60.0f,  6.0f},
};

class Nebularift final : public Effect {
public:
    Nebularift();
    std::span<const ParamInfo> params() const noexcept override { return kParams; }
    std::span<const MeterInfo> meters() const noexcept override { return kMeters; }
    void prepare(double fs, std::uint32_t maxBlock) override;
    void reset() noexcept override;
    void process(float* L, float* R, std::uint32_t n) noexcept override;

private:
    double fs_{48000.0};
    std::vector<float> dlyL_, dlyR_;
    std::uint32_t dlySize_{0};
    std::uint32_t wIdx_{0};

    // 4-tap FDN-style tail (orthogonal mixer over 4 delay lines).
    std::array<std::vector<float>, 4> tap_;
    std::array<std::uint32_t, 4>      tapLen_{};
    std::array<std::uint32_t, 4>      tapW_{};
    std::array<float, 4>              tapLp_{};

    // LFO phase.
    float lfo_{0.0f};
    // HP / LP loop filter states (one-pole each).
    float hpSL_{0.0f}, hpSR_{0.0f};
    float lpSL_{0.0f}, lpSR_{0.0f};
};

} // namespace nebularift
} // namespace hem::rack
