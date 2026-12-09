#pragma once

#include <string_view>

namespace hem {

// Runtime SIMD feature detection. Compile-time AVX2 enablement is done by
// the CMakeLists.txt; this struct tells the DSP whether the CURRENT CPU can
// actually run the AVX2 code path. On the Windows i7-14700HX target this is
// always true; on the Linux sandbox it may be false and we fall back to
// scalar code.
struct SimdFeatures {
    bool sse2  = false;
    bool sse41 = false;
    bool avx   = false;
    bool avx2  = false;
    bool fma3  = false;
};

const SimdFeatures& simdFeatures() noexcept;

std::string_view simdDescription() noexcept;

} // namespace hem
