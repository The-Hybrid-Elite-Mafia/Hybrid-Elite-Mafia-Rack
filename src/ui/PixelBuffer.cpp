#include "ui/PixelBuffer.hpp"
#include "MiniPng.hpp"

#include <algorithm>
#include <cstring>

namespace hem::ui {

void PixelBuffer::resize(int w, int h) {
    w_ = (w < 0) ? 0 : w;
    h_ = (h < 0) ? 0 : h;
    px_.assign(static_cast<std::size_t>(w_) *
               static_cast<std::size_t>(h_) * 4u, 0u);
}

void PixelBuffer::clear(Rgba8 c) noexcept {
    for (std::size_t i = 0; i + 4 <= px_.size(); i += 4) {
        px_[i + 0] = c.r;
        px_[i + 1] = c.g;
        px_[i + 2] = c.b;
        px_[i + 3] = c.a;
    }
}

void PixelBuffer::putPixel(int x, int y, Rgba8 c) noexcept {
    if (x < 0 || y < 0 || x >= w_ || y >= h_) return;
    const std::size_t idx = (static_cast<std::size_t>(y) *
                             static_cast<std::size_t>(w_) + static_cast<std::size_t>(x)) * 4u;
    px_[idx + 0] = c.r;
    px_[idx + 1] = c.g;
    px_[idx + 2] = c.b;
    px_[idx + 3] = c.a;
}

Rgba8 PixelBuffer::getPixel(int x, int y) const noexcept {
    Rgba8 out;
    if (x < 0 || y < 0 || x >= w_ || y >= h_) return out;
    const std::size_t idx = (static_cast<std::size_t>(y) *
                             static_cast<std::size_t>(w_) + static_cast<std::size_t>(x)) * 4u;
    out.r = px_[idx + 0];
    out.g = px_[idx + 1];
    out.b = px_[idx + 2];
    out.a = px_[idx + 3];
    return out;
}

void PixelBuffer::blitAlpha(int dstX, int dstY,
                            const std::uint8_t* src, int srcW, int srcH) noexcept {
    if (!src || srcW <= 0 || srcH <= 0) return;
    const int x0 = std::max(0, dstX);
    const int y0 = std::max(0, dstY);
    const int x1 = std::min(w_, dstX + srcW);
    const int y1 = std::min(h_, dstY + srcH);
    for (int y = y0; y < y1; ++y) {
        for (int x = x0; x < x1; ++x) {
            const std::size_t s = (static_cast<std::size_t>(y - dstY) *
                                   static_cast<std::size_t>(srcW) +
                                   static_cast<std::size_t>(x - dstX)) * 4u;
            const std::uint8_t sa = src[s + 3];
            if (sa == 0) continue;
            const std::size_t d = (static_cast<std::size_t>(y) *
                                   static_cast<std::size_t>(w_) +
                                   static_cast<std::size_t>(x)) * 4u;
            if (sa == 255) {
                px_[d + 0] = src[s + 0];
                px_[d + 1] = src[s + 1];
                px_[d + 2] = src[s + 2];
                px_[d + 3] = 255;
            } else {
                const int a   = sa;
                const int ia  = 255 - a;
                px_[d + 0] = static_cast<std::uint8_t>(
                    (src[s + 0] * a + px_[d + 0] * ia) / 255);
                px_[d + 1] = static_cast<std::uint8_t>(
                    (src[s + 1] * a + px_[d + 1] * ia) / 255);
                px_[d + 2] = static_cast<std::uint8_t>(
                    (src[s + 2] * a + px_[d + 2] * ia) / 255);
                const int da = px_[d + 3] + (a * (255 - px_[d + 3]) / 255);
                px_[d + 3] = static_cast<std::uint8_t>(std::min(255, da));
            }
        }
    }
}

void PixelBuffer::fillRect(int x, int y, int w, int h, Rgba8 c) noexcept {
    const int x0 = std::max(0, x);
    const int y0 = std::max(0, y);
    const int x1 = std::min(w_, x + w);
    const int y1 = std::min(h_, y + h);
    for (int py = y0; py < y1; ++py)
        for (int px = x0; px < x1; ++px)
            putPixel(px, py, c);
}

void PixelBuffer::strokeRect(int x, int y, int w, int h, Rgba8 c) noexcept {
    if (w <= 0 || h <= 0) return;
    for (int px = x; px < x + w; ++px) {
        putPixel(px, y,         c);
        putPixel(px, y + h - 1, c);
    }
    for (int py = y; py < y + h; ++py) {
        putPixel(x,         py, c);
        putPixel(x + w - 1, py, c);
    }
}

bool PixelBuffer::saveToPng(const std::string& path) const {
    if (w_ <= 0 || h_ <= 0) return false;
    return hem::tools::writeRgbaPng(path, px_.data(),
                                    static_cast<std::uint32_t>(w_),
                                    static_cast<std::uint32_t>(h_));
}

} // namespace hem::ui
