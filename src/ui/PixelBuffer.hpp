#pragma once

#include <cstdint>
#include <cstddef>
#include <string>
#include <vector>

namespace hem::ui {

struct Rgba8 {
    std::uint8_t r = 0, g = 0, b = 0, a = 0;
};

// RGBA8, row-major, no padding. Used as the frame buffer the Renderer
// composites into. On Windows the GLFW/ImGui layer uploads this straight
// to an OpenGL texture; in CI we save it to a PNG with MiniPng.
class PixelBuffer {
public:
    PixelBuffer() noexcept = default;
    PixelBuffer(int w, int h) { resize(w, h); }

    void resize(int w, int h);
    void clear(Rgba8 c) noexcept;

    int   width()  const noexcept { return w_; }
    int   height() const noexcept { return h_; }
    std::uint8_t*       data()       noexcept { return px_.data(); }
    const std::uint8_t* data() const noexcept { return px_.data(); }
    std::size_t         byteCount() const noexcept { return px_.size(); }

    // Pixel setter -- no bounds check in release.
    void putPixel(int x, int y, Rgba8 c) noexcept;
    Rgba8 getPixel(int x, int y) const noexcept;

    // SRC-over alpha blend one RGBA sprite buffer on top at dstX/dstY.
    void blitAlpha(int dstX, int dstY,
                   const std::uint8_t* src, int srcW, int srcH) noexcept;

    // Solid fill.
    void fillRect(int x, int y, int w, int h, Rgba8 c) noexcept;

    // 1-pixel stroke.
    void strokeRect(int x, int y, int w, int h, Rgba8 c) noexcept;

    // Save to PNG using the project's MiniPng writer.
    bool saveToPng(const std::string& path) const;

private:
    int w_ = 0;
    int h_ = 0;
    std::vector<std::uint8_t> px_;
};

} // namespace hem::ui
