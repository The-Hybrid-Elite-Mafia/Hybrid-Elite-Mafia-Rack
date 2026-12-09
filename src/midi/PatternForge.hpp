#pragma once

#include "midi/MidiNote.hpp"

#include <array>
#include <cstdint>
#include <random>
#include <string_view>
#include <vector>

namespace hem::midi {

// ---- 32-step Beat Forge ---------------------------------------------------
// Five dedicated percussion lanes exactly as locked in the Tab 4 spec.
enum class DrumLane : int {
    Deep808Sub     = 0, // 01 DEEP 808 SUB
    TrapHiHats     = 1, // 02 TRAP HI-HATS
    BanjoRoll      = 2, // 03 BANJO ROLL
    SlideGtrPerc   = 3, // 04 SLIDE GTR PERC
    FiddleChop     = 4, // 05 FIDDLE CHOP
    Count          = 5
};

inline constexpr int kDrumLanes = static_cast<int>(DrumLane::Count);
inline constexpr int kStepCount = 32;

struct Step {
    bool          on         = false;
    std::uint8_t  velocity   = 100;
    std::uint8_t  probability = 100;  // 0-100%
    std::uint8_t  roll       = 0;     // flam/roll multiplier (0 = none)
};

struct DrumRow {
    DrumLane      lane = DrumLane::Deep808Sub;
    std::string_view name;
    std::uint8_t  midiNote = 36;
    bool          muted = false;
    bool          solo  = false;
    std::array<Step, kStepCount> steps{};
};

class BeatPattern {
public:
    BeatPattern();

    void clear() noexcept;

    DrumRow&       row(DrumLane l) noexcept       { return rows_[static_cast<int>(l)]; }
    const DrumRow& row(DrumLane l) const noexcept { return rows_[static_cast<int>(l)]; }

    void setSwing(float swing01) noexcept { swing_ = std::max(0.0f, std::min(0.5f, swing01)); }
    float swing() const noexcept { return swing_; }

    // Render pattern as a flat list of Notes at the given BPM + tick resolution.
    std::vector<Note> renderMidi(double bpm,
                                 std::int16_t ticksPerQuarter = kTicksPerQuarter) const;

private:
    std::array<DrumRow, kDrumLanes> rows_;
    float swing_ = 0.0f;
};

// One-click generator for the HEM Country-Trap beat: syncopated 808s,
// driving hi-hat rolls, banjo rolls, no snare, no piano.
BeatPattern generateCountryTrapPattern(std::uint32_t seed = 0xC0FFEEu);

// ---- Piano roll -----------------------------------------------------------

class PianoRoll {
public:
    void addNote(const Note& n) { notes_.push_back(n); }
    const std::vector<Note>& notes() const noexcept { return notes_; }
    std::vector<Note>&       notes()       noexcept { return notes_; }
    void clear() noexcept { notes_.clear(); }

    // Snap each note's start to the nearest `gridTicks` boundary at the
    // given strength (0 = none, 1 = full).
    void quantize(int gridTicks, float strength) noexcept;

    // Humanize note starts and velocities by small random deltas.
    void humanize(float startJitterTicks, int velocityJitter, std::uint32_t seed = 42);

    // Simple arpeggiator: rebuilds the note list as consecutive arpeggio
    // steps from the given chord (vector of MIDI pitches) at tick stride.
    static std::vector<Note> arpeggiate(const std::vector<std::uint8_t>& chord,
                                        int startTick, int stepTicks, int noteLenTicks,
                                        int cycles, std::uint8_t velocity = 100);

private:
    std::vector<Note> notes_{};
};

} // namespace hem::midi
