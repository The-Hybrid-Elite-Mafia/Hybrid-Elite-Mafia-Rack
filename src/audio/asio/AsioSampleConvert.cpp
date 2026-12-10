#include "audio/asio/AsioSampleConvert.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace hem::audio {

// Every format handled here is little-endian, like every machine this
// program targets (x64).
static_assert(std::endian::native == std::endian::little,
              "ASIO sample conversion assumes a little-endian CPU");

namespace {

// Bits of signal in an integer format; 0 for float or unsupported formats.
int integerBits(AsioSampleType type) noexcept {
    switch (type) {
        case kAsioSampleInt16LSB:   return 16;
        case kAsioSampleInt24LSB:   return 24;
        case kAsioSampleInt32LSB:   return 32;
        case kAsioSampleInt32LSB16: return 16;
        case kAsioSampleInt32LSB18: return 18;
        case kAsioSampleInt32LSB20: return 20;
        case kAsioSampleInt32LSB24: return 24;
        default:                    return 0;
    }
}

// round(x * fullScale) clipped to the format's code range.
inline std::int32_t quantize(float x, double fullScale) noexcept {
    if (!(x == x)) return 0;                              // NaN
    double v = static_cast<double>(x) * fullScale;
    const double hi = fullScale - 1.0;
    const double lo = -fullScale;
    if (v > hi) v = hi;
    if (v < lo) v = lo;
    return static_cast<std::int32_t>(std::llrint(v));
}

inline float limitUnit(float x) noexcept {
    if (!(x == x)) return 0.0f;
    if (x > 1.0f)  return 1.0f;
    if (x < -1.0f) return -1.0f;
    return x;
}

} // namespace

std::size_t asioBytesPerSample(AsioSampleType type) noexcept {
    switch (type) {
        case kAsioSampleInt16LSB:   return 2;
        case kAsioSampleInt24LSB:   return 3;
        case kAsioSampleInt32LSB:
        case kAsioSampleInt32LSB16:
        case kAsioSampleInt32LSB18:
        case kAsioSampleInt32LSB20:
        case kAsioSampleInt32LSB24:
        case kAsioSampleFloat32LSB: return 4;
        case kAsioSampleFloat64LSB: return 8;
        default:                    return 0;
    }
}

const char* asioSampleTypeName(AsioSampleType type) noexcept {
    switch (type) {
        case kAsioSampleInt16LSB:   return "16-bit integer";
        case kAsioSampleInt24LSB:   return "24-bit integer (packed)";
        case kAsioSampleInt32LSB:   return "32-bit integer";
        case kAsioSampleFloat32LSB: return "32-bit float";
        case kAsioSampleFloat64LSB: return "64-bit float";
        case kAsioSampleInt32LSB16: return "16-bit in 32-bit integer";
        case kAsioSampleInt32LSB18: return "18-bit in 32-bit integer";
        case kAsioSampleInt32LSB20: return "20-bit in 32-bit integer";
        case kAsioSampleInt32LSB24: return "24-bit in 32-bit integer";
        case kAsioSampleInt16MSB:
        case kAsioSampleInt24MSB:
        case kAsioSampleInt32MSB:
        case kAsioSampleFloat32MSB:
        case kAsioSampleFloat64MSB:
        case kAsioSampleInt32MSB16:
        case kAsioSampleInt32MSB18:
        case kAsioSampleInt32MSB20:
        case kAsioSampleInt32MSB24: return "big-endian PCM (not supported)";
        case kAsioSampleDsdInt8LSB1:
        case kAsioSampleDsdInt8MSB1:
        case kAsioSampleDsdInt8NER8: return "DSD (not supported)";
        default:                     return "unknown sample format";
    }
}

void asioFromFloat(AsioSampleType type, const float* src, std::size_t srcStride,
                   void* dst, std::size_t frames) noexcept {
    auto* out = static_cast<unsigned char*>(dst);
    switch (type) {
        case kAsioSampleFloat32LSB:
            for (std::size_t i = 0; i < frames; ++i) {
                const float v = limitUnit(src[i * srcStride]);
                std::memcpy(out + i * 4, &v, 4);
            }
            return;
        case kAsioSampleFloat64LSB:
            for (std::size_t i = 0; i < frames; ++i) {
                const double v = static_cast<double>(limitUnit(src[i * srcStride]));
                std::memcpy(out + i * 8, &v, 8);
            }
            return;
        case kAsioSampleInt16LSB:
            for (std::size_t i = 0; i < frames; ++i) {
                const auto v = static_cast<std::int16_t>(quantize(src[i * srcStride], 32768.0));
                std::memcpy(out + i * 2, &v, 2);
            }
            return;
        case kAsioSampleInt24LSB:
            for (std::size_t i = 0; i < frames; ++i) {
                const auto v = static_cast<std::uint32_t>(quantize(src[i * srcStride], 8388608.0));
                out[i * 3    ] = static_cast<unsigned char>(v & 0xffu);
                out[i * 3 + 1] = static_cast<unsigned char>((v >> 8) & 0xffu);
                out[i * 3 + 2] = static_cast<unsigned char>((v >> 16) & 0xffu);
            }
            return;
        case kAsioSampleInt32LSB:
        case kAsioSampleInt32LSB16:
        case kAsioSampleInt32LSB18:
        case kAsioSampleInt32LSB20:
        case kAsioSampleInt32LSB24: {
            const double fullScale = std::ldexp(1.0, integerBits(type) - 1);
            for (std::size_t i = 0; i < frames; ++i) {
                const std::int32_t v = quantize(src[i * srcStride], fullScale);
                std::memcpy(out + i * 4, &v, 4);
            }
            return;
        }
        default:
            return;   // unsupported formats are rejected when the device opens
    }
}

void asioToFloat(AsioSampleType type, const void* src,
                 float* dst, std::size_t dstStride, std::size_t frames) noexcept {
    const auto* in = static_cast<const unsigned char*>(src);
    switch (type) {
        case kAsioSampleFloat32LSB:
            for (std::size_t i = 0; i < frames; ++i) {
                float v;
                std::memcpy(&v, in + i * 4, 4);
                dst[i * dstStride] = std::isfinite(v) ? v : 0.0f;
            }
            return;
        case kAsioSampleFloat64LSB:
            for (std::size_t i = 0; i < frames; ++i) {
                double v;
                std::memcpy(&v, in + i * 8, 8);
                // Limit before narrowing so a huge double cannot overflow.
                if (!std::isfinite(v)) v = 0.0;
                if (v > 3.0e38)  v = 3.0e38;
                if (v < -3.0e38) v = -3.0e38;
                dst[i * dstStride] = static_cast<float>(v);
            }
            return;
        case kAsioSampleInt16LSB:
            for (std::size_t i = 0; i < frames; ++i) {
                std::int16_t v;
                std::memcpy(&v, in + i * 2, 2);
                dst[i * dstStride] = static_cast<float>(v) * (1.0f / 32768.0f);
            }
            return;
        case kAsioSampleInt24LSB:
            for (std::size_t i = 0; i < frames; ++i) {
                std::uint32_t u = static_cast<std::uint32_t>(in[i * 3])
                                | (static_cast<std::uint32_t>(in[i * 3 + 1]) << 8)
                                | (static_cast<std::uint32_t>(in[i * 3 + 2]) << 16);
                if (u & 0x800000u) u |= 0xff000000u;          // sign-extend
                std::int32_t v;
                std::memcpy(&v, &u, 4);
                dst[i * dstStride] = static_cast<float>(v) * (1.0f / 8388608.0f);
            }
            return;
        case kAsioSampleInt32LSB:
        case kAsioSampleInt32LSB16:
        case kAsioSampleInt32LSB18:
        case kAsioSampleInt32LSB20:
        case kAsioSampleInt32LSB24: {
            const double scale = std::ldexp(1.0, 1 - integerBits(type));
            for (std::size_t i = 0; i < frames; ++i) {
                std::int32_t v;
                std::memcpy(&v, in + i * 4, 4);
                dst[i * dstStride] = static_cast<float>(static_cast<double>(v) * scale);
            }
            return;
        }
        default:
            for (std::size_t i = 0; i < frames; ++i) dst[i * dstStride] = 0.0f;
            return;
    }
}

} // namespace hem::audio
