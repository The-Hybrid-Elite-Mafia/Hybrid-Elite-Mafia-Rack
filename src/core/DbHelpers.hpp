#pragma once

#include <cmath>
#include <algorithm>
#include <limits>

namespace hem {

// 20*log10 conversion between linear amplitude and decibels.
// Matches the DAW mixer convention: 0 dB == unity, -inf dB -> 0.0 linear.

inline constexpr float kMinDb = -144.0f;

inline float linearToDb(float lin) noexcept {
    const float a = std::fabs(lin);
    if (a <= 0.0f) return kMinDb;
    return 20.0f * std::log10(a);
}

inline float dbToLinear(float db) noexcept {
    if (db <= kMinDb) return 0.0f;
    return std::pow(10.0f, db * 0.05f);
}

// Fader taper: knob/fader position 0..1 -> linear gain. Position 0.75 is
// exactly unity (0 dB), the top (1.0) is +5 dB, the bottom is silence;
// gain = (pos / 0.75)^2, i.e. 40*log10(pos / 0.75) dB.
inline constexpr float kFaderUnityPos = 0.75f;

inline float faderGain(float pos) noexcept {
    if (!(pos > 0.0f)) return 0.0f;
    const float r = std::min(pos, 1.0f) / kFaderUnityPos;
    return r * r;
}

// Clamp any DSP sample to a safe range to catch runaway NaN/Inf on the
// audio thread without allocating. Returns true if value was fixed.
inline bool sanitizeSample(float& s) noexcept {
    if (!std::isfinite(s)) { s = 0.0f; return true; }
    constexpr float kLimit = 8.0f; // +18 dBFS hard cap
    if (s >  kLimit) { s =  kLimit; return true; }
    if (s < -kLimit) { s = -kLimit; return true; }
    return false;
}

} // namespace hem
