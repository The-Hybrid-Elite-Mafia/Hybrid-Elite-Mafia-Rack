#pragma once

#include "ui/ControlManifest.hpp"
#include "ui/ParamBus.hpp"

namespace hem::ui {

struct PointerMods {
    bool fine = false;   // Shift held: one tenth of the normal sensitivity
};

// Turns pointer events into parameter changes. No window-system types:
// the app feeds it canvas coordinates (the 1920x1080 design space), and
// so do the tests.
//
//   knob         drag up/down; kKnobTravelPx sweeps the whole range
//   fader/slider drag; the cap moves exactly with the pointer
//   toggle       flips on press        radio   selects on press
//   momentary    fires on press        cycle   next value on press
//   piano key    on while held; dragging across keys plays each in turn
//
// A drag is relative to where it started, so grabbing a control never
// makes its value jump, and it keeps tracking after the pointer leaves
// the control's rectangle until release(). UI thread only.
class ControlInput {
public:
    static constexpr double kFineRatio  = 0.1;
    static constexpr double kWheelNotch = 0.02;   // of the range, per notch

    explicit ControlInput(ParamBus& bus) noexcept : bus_(bus) {}

    // Left button down. Returns the control that took it, or nullptr.
    const ControlDecl* press(Tab tab, double x, double y, PointerMods mods = {}) noexcept;
    // Pointer moved while the button is down.
    void move(double x, double y, PointerMods mods = {}) noexcept;
    // Left button up.
    void release() noexcept;

    // Double-click or right-click: put a knob/fader/slider back to its
    // default. Returns true if a control was reset.
    bool resetToDefault(Tab tab, double x, double y) noexcept;

    // Scroll wheel over a knob/fader/slider. Positive notches raise it.
    bool wheel(Tab tab, double x, double y, double notches,
               PointerMods mods = {}) noexcept;

    const ControlDecl* held() const noexcept { return held_; }

private:
    ParamBus&          bus_;
    const ControlDecl* held_      = nullptr;
    ParamId            heldParam_ = ParamId::None;
    ControlKind        heldKind_  = ControlKind::None;
    Tab                heldTab_   = Tab::ArrangeRiffLab;
    double             lastX_     = 0.0;
    double             lastY_     = 0.0;
    double             position_  = 0.0;   // 0..1, unrounded, of the held control
};

} // namespace hem::ui
