#pragma once

#include <cmath>
#include <cstddef>
#include <numbers>
#include <vector>

namespace hem::dsp {

enum class WindowType : int { Hann = 0, Hamming = 1, Blackman = 2, Rect = 3 };

// Precomputed window. Call resize() once; applyIn() / value() do no heap work.
class Window {
public:
    Window() = default;
    Window(WindowType t, std::size_t n) { init(t, n); }

    void init(WindowType t, std::size_t n) {
        values_.assign(n, 0.0f);
        const double twoPi = 2.0 * std::numbers::pi_v<double>;
        for (std::size_t i = 0; i < n; ++i) {
            const double x = static_cast<double>(i) / static_cast<double>(n > 1 ? (n - 1) : 1);
            double v = 1.0;
            switch (t) {
                case WindowType::Hann:
                    v = 0.5 * (1.0 - std::cos(twoPi * x));
                    break;
                case WindowType::Hamming:
                    v = 0.54 - 0.46 * std::cos(twoPi * x);
                    break;
                case WindowType::Blackman:
                    v = 0.42 - 0.5  * std::cos(twoPi * x)
                             + 0.08 * std::cos(2.0 * twoPi * x);
                    break;
                case WindowType::Rect: v = 1.0; break;
            }
            values_[i] = static_cast<float>(v);
        }
    }

    std::size_t size() const noexcept { return values_.size(); }
    float value(std::size_t i) const noexcept { return values_[i]; }
    const float* data() const noexcept { return values_.data(); }

    void applyIn(float* buf, std::size_t n) const noexcept {
        const std::size_t m = (n < values_.size()) ? n : values_.size();
        for (std::size_t i = 0; i < m; ++i) buf[i] *= values_[i];
    }

private:
    std::vector<float> values_{};
};

} // namespace hem::dsp
