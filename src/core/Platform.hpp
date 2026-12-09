#pragma once

// Hybrid Elite Mafia -- RiffForge Studio
// Platform guards. Windows x64 is the shipping target; Linux is only used by
// the automated test sandbox. Any Win32/WASAPI/WinHTTP call must sit behind
// HEM_WINDOWS with a plain C++23 fallback.

#if defined(_WIN32) || defined(_WIN64)
    #define HEM_WINDOWS 1
#else
    #define HEM_WINDOWS 0
#endif

#if defined(__AVX2__)
    #define HEM_AVX2_COMPILED 1
#else
    #define HEM_AVX2_COMPILED 0
#endif

#if defined(_MSC_VER)
    #define HEM_FORCE_INLINE __forceinline
    #define HEM_RESTRICT __restrict
#elif defined(__GNUC__) || defined(__clang__)
    #define HEM_FORCE_INLINE inline __attribute__((always_inline))
    #define HEM_RESTRICT __restrict__
#else
    #define HEM_FORCE_INLINE inline
    #define HEM_RESTRICT
#endif

namespace hem {

inline constexpr int kDefaultSampleRate = 48000;
inline constexpr int kDefaultBlockSize  = 512;
inline constexpr int kMaxChannels       = 32;

} // namespace hem
