#pragma once

#include "ui/ControlManifest.hpp"

#include <atomic>
#include <cstdint>
#include <cstddef>
#include <string_view>

namespace hem::ui {

// Thread-safe snapshot of every DSP parameter the UI can drive.
// UI thread writes; audio thread reads. No locks on the audio path.
//
// Each ParamId maps to one std::atomic<float>; triggers (buttons) use
// 0.0f -> 1.0f edge semantics with helper fire()/consume().
class ParamBus {
public:
    ParamBus() noexcept;

    // Continuous value in [-1, 1] or any float the engine interprets.
    void   set(ParamId p, float value) noexcept;
    float  get(ParamId p) const noexcept;

    // Momentary trigger: UI calls fire(); engine's next tick calls consume()
    // which returns true once per press and resets to 0.
    void   fire(ParamId p) noexcept;
    bool   consume(ParamId p) noexcept;

    // Bulk reset to a set of defaults (center knobs, bypass buttons, etc.).
    void   resetToDefaults() noexcept;

    // Number of slots -- defined so callers can iterate without knowing
    // ParamId's actual enum size.
    static constexpr std::size_t kNumSlots = 1024;

private:
    static std::size_t index(ParamId p) noexcept;
    std::atomic<float> values_[kNumSlots];
};

} // namespace hem::ui
