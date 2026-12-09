#include "core/SimdDetect.hpp"
#include "core/Platform.hpp"

#include <array>
#include <string>

#if HEM_WINDOWS && defined(_MSC_VER)
    #include <intrin.h>
#elif defined(__GNUC__) || defined(__clang__)
    #include <cpuid.h>
#endif

namespace hem {

namespace {

SimdFeatures detectOnce() noexcept {
    SimdFeatures f{};

#if HEM_WINDOWS && defined(_MSC_VER)
    std::array<int, 4> info{};
    __cpuid(info.data(), 0);
    const int maxLeaf = info[0];

    if (maxLeaf >= 1) {
        __cpuid(info.data(), 1);
        const unsigned ecx1 = static_cast<unsigned>(info[2]);
        const unsigned edx1 = static_cast<unsigned>(info[3]);
        f.sse2  = (edx1 & (1u << 26)) != 0;
        f.sse41 = (ecx1 & (1u << 19)) != 0;
        f.avx   = (ecx1 & (1u << 28)) != 0;
        f.fma3  = (ecx1 & (1u << 12)) != 0;
    }
    if (maxLeaf >= 7) {
        __cpuidex(info.data(), 7, 0);
        const unsigned ebx7 = static_cast<unsigned>(info[1]);
        f.avx2 = (ebx7 & (1u << 5)) != 0;
    }
#elif defined(__GNUC__) || defined(__clang__)
    unsigned eax = 0, ebx = 0, ecx = 0, edx = 0;
    if (__get_cpuid(1, &eax, &ebx, &ecx, &edx)) {
        f.sse2  = (edx & (1u << 26)) != 0;
        f.sse41 = (ecx & (1u << 19)) != 0;
        f.avx   = (ecx & (1u << 28)) != 0;
        f.fma3  = (ecx & (1u << 12)) != 0;
    }
    unsigned a7 = 0, b7 = 0, c7 = 0, d7 = 0;
    if (__get_cpuid_count(7, 0, &a7, &b7, &c7, &d7)) {
        f.avx2 = (b7 & (1u << 5)) != 0;
    }
#else
    // Unknown compiler -- stay in scalar mode.
#endif

    return f;
}

} // namespace

const SimdFeatures& simdFeatures() noexcept {
    static const SimdFeatures f = detectOnce();
    return f;
}

std::string_view simdDescription() noexcept {
    static const std::string s = [] {
        const auto& f = simdFeatures();
        std::string out = "SIMD:";
        if (f.sse2)  out += " SSE2";
        if (f.sse41) out += " SSE4.1";
        if (f.avx)   out += " AVX";
        if (f.avx2)  out += " AVX2";
        if (f.fma3)  out += " FMA3";
        if (out == "SIMD:") out += " scalar";
        return out;
    }();
    return s;
}

} // namespace hem
