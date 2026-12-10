#include "ui/Renderer.hpp"
#include "ui/Theme.hpp"
#include "MiniPngRead.hpp"

#include <algorithm>
#include <cmath>
#include <string>

namespace hem::ui {

namespace {

const char* const kPlateNames[] = {
    "01_arrange_riff_lab_clean.png",
    "02_console_mixer_clean.png",
    "03_instrument_forge_clean.png",
    "04_beat_piano_roll_clean.png",
    "05_acestep_studio_clean.png",
};

Rgba8 themeAccent(Accent a) noexcept {
    switch (a) {
        case Accent::Cyan:  return {0x00, 0xF0, 0xFF, 0xFF};
        case Accent::Amber: return {0xFF, 0x8C, 0x00, 0xFF};
        case Accent::Green: return {0x00, 0xFF, 0x6A, 0xFF};
        case Accent::White: default: return {0xE0, 0xE6, 0xF0, 0xFF};
    }
}

// Map a SpriteKind + Accent + value-is-active flag to the filename on disk.
std::string spriteFileFor(SpriteKind k, Accent a, bool active) noexcept {
    switch (k) {
        case SpriteKind::KnobCap:        return "knob_cap_64.png";
        case SpriteKind::KnobRingCyan:   return "knob_ring_cyan_72.png";
        case SpriteKind::KnobRingAmber:  return "knob_ring_amber_72.png";
        case SpriteKind::KnobRingGreen:  return "knob_ring_green_72.png";
        case SpriteKind::FaderCapVert:   return "fader_cap_vertical.png";
        case SpriteKind::FaderTrackVert: return "fader_track_vertical.png";
        case SpriteKind::SliderCapHoriz: return "slider_cap_horizontal.png";
        case SpriteKind::SliderTrackH:   return "slider_track_horizontal.png";
        case SpriteKind::ToggleUp:       return active ? "toggle_down.png" : "toggle_up.png";
        case SpriteKind::ToggleDown:     return "toggle_down.png";
        case SpriteKind::ButtonPlay:     return active ? "button_play_lit.png"  : "button_play_unlit.png";
        case SpriteKind::ButtonStop:     return active ? "button_stop_lit.png"  : "button_stop_unlit.png";
        case SpriteKind::ButtonPause:    return active ? "button_pause_lit.png" : "button_pause_unlit.png";
        case SpriteKind::ButtonRec:      return active ? "button_rec_lit.png"   : "button_rec_unlit.png";
        case SpriteKind::ButtonLoop:     return active ? "button_loop_lit.png"  : "button_loop_unlit.png";
        case SpriteKind::ButtonMetro:    return active ? "button_metro_lit.png" : "button_metro_unlit.png";
        case SpriteKind::ButtonMute:     return active ? "button_mute_lit.png"  : "button_mute_unlit.png";
        case SpriteKind::ButtonSolo:     return active ? "button_solo_lit.png"  : "button_solo_unlit.png";
        case SpriteKind::ButtonPhase:    return active ? "button_phase_lit.png" : "button_phase_unlit.png";
        case SpriteKind::StepPad:
            if (!active) return "pad_off.png";
            switch (a) {
                case Accent::Amber: return "pad_on_amber.png";
                case Accent::Green: return "pad_on_green.png";
                default:            return "pad_on_cyan.png";
            }
        case SpriteKind::LedLadderSeg:
            switch (a) {
                case Accent::Amber: return "led_orange.png";
                case Accent::Green: return "led_green.png";
                default:            return "led_yellow.png";
            }
        case SpriteKind::VuNeedle:       return "vu_needle.png";
        case SpriteKind::PianoWhiteKey:  return active ? "piano_key_white_down.png" : "piano_key_white_up.png";
        case SpriteKind::PianoBlackKey:  return active ? "piano_key_black_down.png" : "piano_key_black_up.png";
        case SpriteKind::TransientMark:  return "transient_marker.png";
        case SpriteKind::PitchBlob:      return "pitch_blob.png";
        case SpriteKind::LaunchButton:   return "launch_button_small.png";
    }
    return "";
}

} // namespace

Renderer::Renderer(std::string faceplatesRoot) : root_(std::move(faceplatesRoot)) {}

bool Renderer::ensureAssetsLoaded() {
    if (loaded_) return true;
    loaded_ = true;
    for (int i = 0; i < 5; ++i) {
        hem::png::Image img;
        const std::string path = root_ + "/clean_plates/" + kPlateNames[i];
        if (hem::png::load(path, img)) {
            Image& e = plates_[i];
            e.w = static_cast<int>(img.width);
            e.h = static_cast<int>(img.height);
            e.rgba = std::move(img.pixels);
        }
    }
    static const char* const kSprites[] = {
        "knob_cap_64.png","knob_ring_cyan_72.png","knob_ring_amber_72.png","knob_ring_green_72.png",
        "fader_cap_vertical.png","fader_track_vertical.png",
        "slider_cap_horizontal.png","slider_track_horizontal.png",
        "toggle_up.png","toggle_down.png",
        "button_play_lit.png","button_play_unlit.png","button_stop_lit.png","button_stop_unlit.png",
        "button_pause_lit.png","button_pause_unlit.png","button_rec_lit.png","button_rec_unlit.png",
        "button_loop_lit.png","button_loop_unlit.png","button_metro_lit.png","button_metro_unlit.png",
        "button_mute_lit.png","button_mute_unlit.png","button_solo_lit.png","button_solo_unlit.png",
        "button_phase_lit.png","button_phase_unlit.png",
        "pad_off.png","pad_on_cyan.png","pad_on_amber.png","pad_on_green.png",
        "led_green.png","led_yellow.png","led_orange.png","led_red.png",
        "vu_needle.png",
        "piano_key_white_up.png","piano_key_white_down.png",
        "piano_key_black_up.png","piano_key_black_down.png",
        "transient_marker.png","pitch_blob.png",
        "launch_button_small.png","launch_button_large.png",
    };
    for (const char* name : kSprites) {
        hem::png::Image img;
        const std::string path = root_ + "/sprites/" + name;
        if (hem::png::load(path, img)) {
            Image& e = sprites_[name];
            e.w = static_cast<int>(img.width);
            e.h = static_cast<int>(img.height);
            e.rgba = std::move(img.pixels);
        }
    }
    return true;
}

const Renderer::Image& Renderer::sprite(std::string_view name) const {
    static Image empty;
    const auto it = sprites_.find(std::string(name));
    return (it == sprites_.end()) ? empty : it->second;
}

const Renderer::Image& Renderer::plate(Tab t) const {
    static Image empty;
    const auto it = plates_.find(static_cast<int>(t));
    return (it == plates_.end()) ? empty : it->second;
}

void Renderer::drawSprite(PixelBuffer& dst, const Image& img, const Rect& r) const {
    if (!img.valid() || r.w <= 0 || r.h <= 0) return;
    // Nearest-neighbor scale from (img.w, img.h) -> (r.w, r.h)
    for (int py = 0; py < r.h; ++py) {
        const int sy = (py * img.h) / r.h;
        for (int px = 0; px < r.w; ++px) {
            const int sx = (px * img.w) / r.w;
            const std::size_t s = (static_cast<std::size_t>(sy) *
                                    static_cast<std::size_t>(img.w) +
                                    static_cast<std::size_t>(sx)) * 4u;
            const std::uint8_t sa = img.rgba[s + 3];
            if (sa == 0) continue;
            const int dx = r.x + px;
            const int dy = r.y + py;
            if (dx < 0 || dy < 0 || dx >= dst.width() || dy >= dst.height()) continue;
            Rgba8 c{img.rgba[s + 0], img.rgba[s + 1], img.rgba[s + 2], sa};
            if (sa < 255) {
                const Rgba8 under = dst.getPixel(dx, dy);
                const int a  = sa;
                const int ia = 255 - a;
                c.r = static_cast<std::uint8_t>((c.r * a + under.r * ia) / 255);
                c.g = static_cast<std::uint8_t>((c.g * a + under.g * ia) / 255);
                c.b = static_cast<std::uint8_t>((c.b * a + under.b * ia) / 255);
                c.a = 255;
            }
            dst.putPixel(dx, dy, c);
        }
    }
}

void Renderer::overlayKnobIndicator(PixelBuffer& dst, const Rect& r,
                                    float value01, Rgba8 accent) const {
    const float v = std::clamp(value01, 0.0f, 1.0f);
    // Sweep -135deg .. +135deg; v=0.5 is straight up.
    const float ang = (-135.0f + v * 270.0f) * 3.14159265f / 180.0f;
    const int cx = r.x + r.w / 2;
    const int cy = r.y + r.h / 2;
    const int radius = (std::min(r.w, r.h) / 2) - 4;
    if (radius <= 2) return;
    for (int i = 2; i < radius; ++i) {
        const double fi = static_cast<double>(i);
        const int x = cx + static_cast<int>(std::sin(static_cast<double>(ang)) * fi);
        const int y = cy - static_cast<int>(std::cos(static_cast<double>(ang)) * fi);
        dst.putPixel(x,     y,     accent);
        dst.putPixel(x + 1, y,     accent);
        dst.putPixel(x,     y + 1, accent);
    }
}

void Renderer::overlayFaderIndicator(PixelBuffer& dst, const Rect& r,
                                     float value01, Rgba8 accent) const {
    const float v = std::clamp(value01, 0.0f, 1.0f);
    if (r.w > r.h) {
        // horizontal
        const int x = r.x + static_cast<int>(v * static_cast<float>(r.w - 1));
        for (int py = r.y; py < r.y + r.h; ++py) {
            dst.putPixel(x,     py, accent);
            dst.putPixel(x + 1, py, accent);
        }
    } else {
        // vertical (0 at bottom, 1 at top)
        const int y = r.y + r.h - 1 - static_cast<int>(v * static_cast<float>(r.h - 1));
        for (int px = r.x; px < r.x + r.w; ++px) {
            dst.putPixel(px, y,     accent);
            dst.putPixel(px, y + 1, accent);
        }
    }
}

void Renderer::paintTab(Tab tab, const ParamBus& bus, PixelBuffer& dst) const {
    if (dst.width() != kCanvasWidth || dst.height() != kCanvasHeight) {
        dst.resize(kCanvasWidth, kCanvasHeight);
    }
    // 1) clean chassis plate.
    const Image& bg = plate(tab);
    if (bg.valid()) {
        drawSprite(dst, bg, Rect{0, 0, kCanvasWidth, kCanvasHeight});
    } else {
        dst.clear(Rgba8{0x0B, 0x0D, 0x10, 0xFF});
    }

    // 2) walk the manifest and stamp every control for this tab.
    std::size_t n = 0;
    const auto* m = controlManifest(n);
    for (std::size_t i = 0; i < n; ++i) {
        const auto& c = m[i];
        if (c.tab != tab) continue;

        // The parameter this control shows right now (bank / selected
        // track applied) and where it sits in its range.
        const ControlKind kind  = controlKind(c);
        const ParamId     param = resolveParam(c, bus);
        const ParamSpec   spec  = paramSpec(param);
        const float       raw   = bus.get(param);
        const float       pos   = spec.known ? toNormalized(spec, raw) : 0.0f;

        bool active = false;
        switch (kind) {
            case ControlKind::Toggle:
            case ControlKind::Gate:
            case ControlKind::Momentary: active = raw >= 0.5f; break;
            case ControlKind::Radio:     active = std::fabs(raw - c.value) < 0.5f; break;
            default: break;
        }

        const Rgba8 accent = themeAccent(c.accent);
        const auto stamp = [&](const std::string& file, const Rect& r) {
            const Image& img = sprite(file);
            if (img.valid()) {
                drawSprite(dst, img, r);
            } else {
                // Missing asset -> fall back to a filled rect in the accent color.
                Rgba8 tint = accent;
                tint.a = 0x40;
                dst.fillRect(r.x, r.y, r.w, r.h, tint);
                dst.strokeRect(r.x, r.y, r.w, r.h, accent);
            }
        };

        if (kind == ControlKind::FaderVert) {
            // Track over the whole rect, cap at the value: top = maximum.
            const int travel = controlTravelPx(c);
            const int capY = c.rect.y + static_cast<int>(
                std::lround((1.0f - pos) * static_cast<float>(travel)));
            stamp("fader_track_vertical.png", c.rect);
            stamp("fader_cap_vertical.png",
                  Rect{c.rect.x, capY, c.rect.w, kFaderCapLength});
            overlayFaderIndicator(dst, Rect{c.rect.x, capY, c.rect.w, kFaderCapLength},
                                  0.5f, accent);
        } else if (kind == ControlKind::SliderHoriz) {
            const int travel = controlTravelPx(c);
            const int capX = c.rect.x + static_cast<int>(
                std::lround(pos * static_cast<float>(travel)));
            stamp("slider_track_horizontal.png", c.rect);
            stamp("slider_cap_horizontal.png",
                  Rect{capX, c.rect.y, kSliderCapLength, c.rect.h});
            overlayFaderIndicator(dst, Rect{capX, c.rect.y, kSliderCapLength, c.rect.h},
                                  0.5f, accent);
        } else {
            stamp(spriteFileFor(c.sprite, c.accent, active), c.rect);
            if (kind == ControlKind::Knob)
                overlayKnobIndicator(dst, c.rect, pos, accent);
        }
    }
}

} // namespace hem::ui
