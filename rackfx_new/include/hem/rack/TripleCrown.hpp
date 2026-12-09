// =============================================================================
//  HEM TRIPLECROWN - three-topology mastering compressor.
//  VISUAL STYLE: B (Warm Amber Tube / Analog)
//  Three selectable output topologies on one panel:
//      DISCRETE   - clean solid-state VCA, transparent
//      CLASS-A    - single-ended class-A valve stage, 2nd-harmonic even bias
//      IRON       - output transformer stage, 3rd-harmonic odd bias + top-end bloom
//  Gain is compensated so every topology stays at unity bypass; the only audible
//  difference between modes is the harmonic + saturation character.
//  Signal path: SC_HPF -> VCA_DETECTOR -> GAIN_REDUCTION -> TOPOLOGY_STAGE -> OUTPUT.
//  Dead flat on load: INPUT 0 dB, THRESHOLD 0 dB, RATIO 1:1, OUTPUT 0 dB, MIX 100%, TOPOLOGY Discrete.
//  Audio thread: zero allocations, zero locks. Meters published via lock-free atomics.
//  ASSUMED: harmonic coefficients for Class-A and Iron are HEM-original curves,
//  not measurements of any product.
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
namespace triplecrown {

using hc::fx::Effect;
using hc::fx::ParamInfo;
using hc::fx::MeterInfo;
using hc::fx::Taper;

enum P {
    kInput, kThreshold, kRatio, kAttack, kRelease, kTopology,
    kSidechainHpf, kMix, kOutput, kBypass, kCount
};

constexpr const char* kTopoN[] = {"DISCRETE", "CLASS-A", "IRON"};
constexpr const char* kOnOff[] = {"OFF", "ON"};

inline const ParamInfo kParams[kCount] = {
    {"input",        "INPUT",         "dB",  -24.0f,  24.0f,   0.0f},
    {"threshold",    "THRESHOLD",     "dB",  -60.0f,   0.0f,   0.0f},
    {"ratio",        "RATIO",         "",      1.0f,  20.0f,   1.0f, Taper::Log},
    {"attack",       "ATTACK",        "ms",    0.1f, 100.0f,   5.0f, Taper::Log},
    {"release",      "RELEASE",       "ms",   10.0f,1200.0f, 150.0f, Taper::Log},
    {"topology",     "TOPOLOGY",      "",      0.0f,   2.0f,   0.0f, Taper::Choice, kTopoN},
    {"sc_hpf",       "SC HPF",        "Hz",   20.0f, 500.0f,  20.0f, Taper::Log},
    {"mix",          "MIX",           "%",     0.0f, 100.0f, 100.0f},
    {"output",       "OUTPUT",        "dB",  -24.0f,  24.0f,   0.0f},
    {"bypass",       "MASTER BYPASS", "",      0.0f,   1.0f,   0.0f, Taper::Toggle, kOnOff},
};

inline const MeterInfo kMeters[] = {
    {"IN L",  "dBFS", -60.0f,  6.0f},
    {"IN R",  "dBFS", -60.0f,  6.0f},
    {"GR",    "dB",   -24.0f,  0.0f},
    {"OUT L", "dBFS", -60.0f,  6.0f},
    {"OUT R", "dBFS", -60.0f,  6.0f},
};

class TripleCrown final : public Effect {
public:
    TripleCrown();
    std::span<const ParamInfo> params() const noexcept override { return kParams; }
    std::span<const MeterInfo> meters() const noexcept override { return kMeters; }
    void prepare(double fs, std::uint32_t maxBlock) override;
    void reset() noexcept override;
    void process(float* L, float* R, std::uint32_t n) noexcept override;

private:
    double fs_{48000.0};
    float  envDb_{0.0f};
    float  attC_{0.0f}, relC_{0.0f};
    float  scHpfL_{0.0f}, scHpfR_{0.0f};
    float  scHpfA_{0.0f};

    [[nodiscard]] float stageDiscrete(float x) const noexcept;
    [[nodiscard]] float stageClassA(float x) const noexcept;
    [[nodiscard]] float stageIron(float x) const noexcept;
};

} // namespace triplecrown
} // namespace hem::rack
