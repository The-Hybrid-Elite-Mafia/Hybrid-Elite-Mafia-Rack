#include "ui/ControlInput.hpp"
#include "ui/HitTest.hpp"

#include <algorithm>
#include <cmath>

namespace hem::ui {

namespace {

bool isDraggable(ControlKind k) noexcept {
    return k == ControlKind::Knob || k == ControlKind::FaderVert ||
           k == ControlKind::SliderHoriz;
}

const ControlDecl* controlAt(Tab tab, double x, double y) noexcept {
    return hitTest(tab, static_cast<int>(std::floor(x)), static_cast<int>(std::floor(y)));
}

} // namespace

const ControlDecl* ControlInput::press(Tab tab, double x, double y, PointerMods) noexcept {
    release();

    const ControlDecl* hit = controlAt(tab, x, y);
    if (!hit) return nullptr;
    const ControlKind kind  = controlKind(*hit);
    const ParamId     param = resolveParam(*hit, bus_);
    if (kind == ControlKind::None || param == ParamId::None) return nullptr;
    const ParamSpec spec = paramSpec(param);

    switch (kind) {
        case ControlKind::Momentary:
            bus_.fire(param);
            break;
        case ControlKind::Toggle:
            bus_.set(param, bus_.get(param) >= 0.5f ? 0.0f : 1.0f);
            break;
        case ControlKind::Radio:
            bus_.set(param, std::clamp(hit->value, spec.min, spec.max));
            break;
        case ControlKind::Cycle: {
            float next = bus_.get(param) + spec.step;
            if (next > spec.max + 0.5f * spec.step) next = spec.min;
            bus_.set(param, fromNormalized(spec, toNormalized(spec, next)));
            break;
        }
        case ControlKind::Gate:
            bus_.set(param, 1.0f);
            break;
        case ControlKind::Knob:
        case ControlKind::FaderVert:
        case ControlKind::SliderHoriz:
            position_ = static_cast<double>(toNormalized(spec, bus_.get(param)));
            break;
        case ControlKind::None:
            break;
    }

    held_      = hit;
    heldParam_ = param;
    heldKind_  = kind;
    heldTab_   = tab;
    lastX_     = x;
    lastY_     = y;
    return hit;
}

void ControlInput::move(double x, double y, PointerMods mods) noexcept {
    if (!held_) return;

    if (heldKind_ == ControlKind::Gate) {
        // Glissando: sliding onto another key releases this one.
        const ControlDecl* over = controlAt(heldTab_, x, y);
        if (over && over != held_ && controlKind(*over) == ControlKind::Gate) {
            const ParamId next = resolveParam(*over, bus_);
            if (next != ParamId::None) {
                bus_.set(heldParam_, 0.0f);
                bus_.set(next, 1.0f);
                held_      = over;
                heldParam_ = next;
            }
        }
    } else if (isDraggable(heldKind_)) {
        const double travel = static_cast<double>(controlTravelPx(*held_));
        const double pixels = (heldKind_ == ControlKind::SliderHoriz) ? (x - lastX_)
                                                                     : (lastY_ - y);
        const double scale  = mods.fine ? kFineRatio : 1.0;
        position_ = std::clamp(position_ + pixels / travel * scale, 0.0, 1.0);
        bus_.set(heldParam_,
                 fromNormalized(paramSpec(heldParam_), static_cast<float>(position_)));
    }
    lastX_ = x;
    lastY_ = y;
}

void ControlInput::release() noexcept {
    if (!held_) return;
    if (heldKind_ == ControlKind::Gate) {
        bus_.set(heldParam_, 0.0f);
    } else if (isDraggable(heldKind_)) {
        const ParamSpec spec = paramSpec(heldParam_);
        if (spec.springBack) bus_.set(heldParam_, spec.def);
    }
    held_      = nullptr;
    heldParam_ = ParamId::None;
    heldKind_  = ControlKind::None;
}

bool ControlInput::resetToDefault(Tab tab, double x, double y) noexcept {
    const ControlDecl* hit = controlAt(tab, x, y);
    if (!hit || !isDraggable(controlKind(*hit))) return false;
    const ParamId param = resolveParam(*hit, bus_);
    if (param == ParamId::None) return false;
    bus_.set(param, paramSpec(param).def);
    if (hit == held_) position_ = static_cast<double>(
        toNormalized(paramSpec(param), paramSpec(param).def));
    return true;
}

bool ControlInput::wheel(Tab tab, double x, double y, double notches,
                         PointerMods mods) noexcept {
    const ControlDecl* hit = controlAt(tab, x, y);
    if (!hit || !isDraggable(controlKind(*hit))) return false;
    const ParamId param = resolveParam(*hit, bus_);
    if (param == ParamId::None) return false;
    const ParamSpec spec = paramSpec(param);

    const double span = static_cast<double>(spec.max - spec.min);
    double perNotch = kWheelNotch * (mods.fine ? kFineRatio : 1.0);
    if (spec.type == ParamType::Stepped && span > 0.0)
        perNotch = static_cast<double>(spec.step) / span;   // one step per notch

    const double now  = static_cast<double>(toNormalized(spec, bus_.get(param)));
    const double next = std::clamp(now + notches * perNotch, 0.0, 1.0);
    bus_.set(param, fromNormalized(spec, static_cast<float>(next)));
    if (hit == held_) position_ = next;
    return true;
}

} // namespace hem::ui
