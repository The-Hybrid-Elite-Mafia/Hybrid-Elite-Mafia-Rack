#pragma once

#include "ui/ControlManifest.hpp"

namespace hem::ui {

// Returns the ControlDecl whose rect contains (x,y) on the given tab, or
// nullptr. The first match wins; the manifest already guarantees no two
// controls overlap on a tab so first == only.
const ControlDecl* hitTest(Tab tab, int x, int y) noexcept;

} // namespace hem::ui
