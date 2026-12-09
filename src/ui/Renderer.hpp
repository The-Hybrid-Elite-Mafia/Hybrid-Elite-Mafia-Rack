#pragma once

#include "ui/ControlManifest.hpp"
#include "ui/PixelBuffer.hpp"
#include "ui/ParamBus.hpp"

#include <string>
#include <unordered_map>

namespace hem::ui {

// Software compositor that paints a tab into a PixelBuffer by loading the
// clean chassis plate and stamping every control sprite from the manifest
// at its exact (x,y,w,h), with a value-indicator overlay driven by the
// ParamBus. Used both by the Windows GLFW layer (uploaded as a texture)
// and the CI render harness (saved to PNG for visual verification).
class Renderer {
public:
    explicit Renderer(std::string faceplatesRoot);

    // Lazy-load PNG assets. Returns false if the asset cannot be loaded;
    // subsequent paints will emit the tinted clean color for missing bits.
    bool ensureAssetsLoaded();

    // Paint tab into dst (resized to 1920x1080 if not already). ParamBus
    // supplies the current knob positions / button states.
    void paintTab(Tab tab, const ParamBus& bus, PixelBuffer& dst) const;

private:
    struct Image {
        int w = 0, h = 0;
        std::vector<std::uint8_t> rgba;
        bool valid() const noexcept { return w > 0 && h > 0 && !rgba.empty(); }
    };

    const Image& sprite(std::string_view name) const;
    const Image& plate (Tab t)                const;

    void drawSprite(PixelBuffer& dst, const Image& img, const Rect& r) const;
    void overlayKnobIndicator(PixelBuffer& dst, const Rect& r,
                              float value01, Rgba8 accent) const;
    void overlayFaderIndicator(PixelBuffer& dst, const Rect& r,
                               float value01, Rgba8 accent) const;

    std::string                                         root_;
    mutable std::unordered_map<std::string, Image>      sprites_;
    mutable std::unordered_map<int, Image>              plates_;
    mutable bool                                        loaded_ = false;
};

} // namespace hem::ui
