#include "daw/Transport.hpp"

// Header-defined; this TU exists so the build system can emit a real
// object file for Transport and the linker can expose a stable symbol if
// any future inline is pulled out.

namespace hem {
// Reserved for future out-of-line Transport logic (tempo map, MBT display).
} // namespace hem
