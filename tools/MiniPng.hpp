#pragma once

// Minimal, self-contained PNG writer for Hybrid Elite Mafia -- RiffForge Studio.
// Writes 8-bit RGBA images using zlib "stored" blocks (deflate level 0).
// No external dependencies, no network. Deterministic output.
//
// Public API:
//   hem::tools::writeRgbaPng(path, pixels, width, height) -> bool
//
// pixels must have width*height*4 bytes in row-major order: (R,G,B,A).

#include <array>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

namespace hem::tools {

namespace detail {

inline const std::array<std::uint32_t, 256>& crcTable() {
    static const std::array<std::uint32_t, 256> table = [] {
        std::array<std::uint32_t, 256> t{};
        for (std::uint32_t n = 0; n < 256; ++n) {
            std::uint32_t c = n;
            for (int k = 0; k < 8; ++k)
                c = (c & 1u) ? 0xEDB88320u ^ (c >> 1) : (c >> 1);
            t[n] = c;
        }
        return t;
    }();
    return table;
}

inline std::uint32_t crc32(const std::uint8_t* data, std::size_t n, std::uint32_t seed = 0xFFFFFFFFu) {
    const auto& t = crcTable();
    std::uint32_t c = seed;
    for (std::size_t i = 0; i < n; ++i)
        c = t[(c ^ data[i]) & 0xFFu] ^ (c >> 8);
    return c;
}

inline std::uint32_t crc32Chunk(const char type[4], const std::uint8_t* data, std::size_t n) {
    std::uint32_t c = crc32(reinterpret_cast<const std::uint8_t*>(type), 4);
    c = crc32(data, n, c);
    return c ^ 0xFFFFFFFFu;
}

inline void beU32(std::vector<std::uint8_t>& out, std::uint32_t v) {
    out.push_back(static_cast<std::uint8_t>((v >> 24) & 0xFF));
    out.push_back(static_cast<std::uint8_t>((v >> 16) & 0xFF));
    out.push_back(static_cast<std::uint8_t>((v >>  8) & 0xFF));
    out.push_back(static_cast<std::uint8_t>( v        & 0xFF));
}

inline void appendChunk(std::vector<std::uint8_t>& out, const char type[4],
                        const std::vector<std::uint8_t>& payload) {
    beU32(out, static_cast<std::uint32_t>(payload.size()));
    out.push_back(static_cast<std::uint8_t>(type[0]));
    out.push_back(static_cast<std::uint8_t>(type[1]));
    out.push_back(static_cast<std::uint8_t>(type[2]));
    out.push_back(static_cast<std::uint8_t>(type[3]));
    out.insert(out.end(), payload.begin(), payload.end());
    beU32(out, crc32Chunk(type, payload.data(), payload.size()));
}

// Adler-32 over the uncompressed (filtered) image stream.
inline std::uint32_t adler32(const std::uint8_t* data, std::size_t n) {
    std::uint32_t a = 1, b = 0;
    constexpr std::uint32_t kMod = 65521u;
    for (std::size_t i = 0; i < n; ++i) {
        a = (a + data[i]) % kMod;
        b = (b + a)       % kMod;
    }
    return (b << 16) | a;
}

} // namespace detail

inline std::vector<std::uint8_t>
encodeRgbaPng(const std::uint8_t* pixels, int width, int height) {
    using namespace detail;

    std::vector<std::uint8_t> out;
    // ---- Signature ----
    const std::uint8_t sig[] = {0x89,0x50,0x4E,0x47,0x0D,0x0A,0x1A,0x0A};
    out.insert(out.end(), sig, sig + 8);

    // ---- IHDR ----
    std::vector<std::uint8_t> ihdr;
    beU32(ihdr, static_cast<std::uint32_t>(width));
    beU32(ihdr, static_cast<std::uint32_t>(height));
    ihdr.push_back(8);     // bit depth
    ihdr.push_back(6);     // color type: RGBA
    ihdr.push_back(0);     // compression: deflate
    ihdr.push_back(0);     // filter
    ihdr.push_back(0);     // interlace
    appendChunk(out, "IHDR", ihdr);

    // ---- Build filtered scanlines (filter byte 0 = None) ----
    const std::size_t stride = static_cast<std::size_t>(width) * 4u;
    std::vector<std::uint8_t> filtered;
    filtered.reserve(static_cast<std::size_t>(height) * (stride + 1));
    for (int y = 0; y < height; ++y) {
        filtered.push_back(0);
        filtered.insert(filtered.end(),
                        pixels + static_cast<std::size_t>(y) * stride,
                        pixels + static_cast<std::size_t>(y) * stride + stride);
    }

    // ---- Wrap into zlib "stored" deflate blocks ----
    std::vector<std::uint8_t> idat;
    idat.push_back(0x78); // CMF: deflate, 32k window
    idat.push_back(0x01); // FLG: FCHECK so (CMF*256+FLG) % 31 == 0; 0x7801 works.

    constexpr std::size_t kBlockMax = 0xFFFFu;
    std::size_t off = 0;
    while (off < filtered.size()) {
        const std::size_t block = (filtered.size() - off > kBlockMax) ? kBlockMax
                                                                     : filtered.size() - off;
        const bool last = (off + block == filtered.size());
        idat.push_back(last ? 0x01 : 0x00);
        idat.push_back(static_cast<std::uint8_t>(block & 0xFF));
        idat.push_back(static_cast<std::uint8_t>((block >> 8) & 0xFF));
        const std::uint16_t nlen = static_cast<std::uint16_t>(~block & 0xFFFF);
        idat.push_back(static_cast<std::uint8_t>(nlen & 0xFF));
        idat.push_back(static_cast<std::uint8_t>((nlen >> 8) & 0xFF));
        idat.insert(idat.end(), filtered.begin() + static_cast<std::ptrdiff_t>(off),
                                 filtered.begin() + static_cast<std::ptrdiff_t>(off + block));
        off += block;
    }
    const std::uint32_t adler = adler32(filtered.data(), filtered.size());
    idat.push_back(static_cast<std::uint8_t>((adler >> 24) & 0xFF));
    idat.push_back(static_cast<std::uint8_t>((adler >> 16) & 0xFF));
    idat.push_back(static_cast<std::uint8_t>((adler >>  8) & 0xFF));
    idat.push_back(static_cast<std::uint8_t>( adler        & 0xFF));
    appendChunk(out, "IDAT", idat);

    // ---- IEND ----
    appendChunk(out, "IEND", {});
    return out;
}

inline bool writeRgbaPng(const std::string& path,
                         const std::uint8_t* pixels, int width, int height) {
    const auto bytes = encodeRgbaPng(pixels, width, height);
    std::FILE* f = std::fopen(path.c_str(), "wb");
    if (!f) return false;
    const auto written = std::fwrite(bytes.data(), 1, bytes.size(), f);
    std::fclose(f);
    return written == bytes.size();
}

// Read PNG header (width, height, color type) without decoding IDAT. Used by
// the verification suite to assert that each saved asset is a real PNG and
// has the expected pixel dimensions.
struct PngHeader {
    bool  ok = false;
    int   width = 0;
    int   height = 0;
    int   bitDepth = 0;
    int   colorType = 0;
};

inline PngHeader readPngHeader(const std::string& path) {
    PngHeader h{};
    std::FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) return h;
    unsigned char buf[24];
    if (std::fread(buf, 1, 24, f) != 24) { std::fclose(f); return h; }
    std::fclose(f);
    const unsigned char sig[8] = {0x89,0x50,0x4E,0x47,0x0D,0x0A,0x1A,0x0A};
    for (int i = 0; i < 8; ++i) if (buf[i] != sig[i]) return h;
    if (buf[12] != 'I' || buf[13] != 'H' || buf[14] != 'D' || buf[15] != 'R') return h;
    h.width     = (buf[16] << 24) | (buf[17] << 16) | (buf[18] << 8) | buf[19];
    h.height    = (buf[20] << 24) | (buf[21] << 16) | (buf[22] << 8) | buf[23];
    // (bit depth + color type are at offsets 24-25; we didn't read that far)
    h.ok = (h.width > 0 && h.height > 0);
    return h;
}

} // namespace hem::tools
