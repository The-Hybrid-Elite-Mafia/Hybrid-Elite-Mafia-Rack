#pragma once

#include <cmath>
#include <cstdint>
#include <string_view>

namespace hem::midi {

struct Note {
    std::int32_t startTick = 0;
    std::int32_t lengthTicks = 0;
    std::uint8_t pitch = 60;       // MIDI note number
    std::uint8_t velocity = 100;
    std::uint8_t channel = 0;
};

inline constexpr std::int32_t kTicksPerQuarter = 480;

// Convert a frequency in Hz to the nearest MIDI pitch (A4 = 69 = 440Hz).
inline std::uint8_t hzToMidi(float hz) noexcept {
    if (hz <= 0.0f) return 0;
    const float midi = 69.0f + 12.0f * std::log2(hz / 440.0f);
    if (midi < 0.0f)    return 0;
    if (midi > 127.0f)  return 127;
    return static_cast<std::uint8_t>(midi + 0.5f);
}

inline float midiToHz(std::uint8_t pitch) noexcept {
    return 440.0f * std::pow(2.0f, (static_cast<float>(pitch) - 69.0f) / 12.0f);
}

} // namespace hem::midi
