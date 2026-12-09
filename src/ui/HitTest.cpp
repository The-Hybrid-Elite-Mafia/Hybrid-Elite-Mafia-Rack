#include "ui/HitTest.hpp"

namespace hem::ui {

const ControlDecl* hitTest(Tab tab, int x, int y) noexcept {
    std::size_t n = 0;
    const auto* m = controlManifest(n);
    for (std::size_t i = 0; i < n; ++i) {
        if (m[i].tab != tab) continue;
        const auto& r = m[i].rect;
        if (x >= r.x && x < r.x + r.w && y >= r.y && y < r.y + r.h) {
            return &m[i];
        }
    }
    return nullptr;
}

} // namespace hem::ui
