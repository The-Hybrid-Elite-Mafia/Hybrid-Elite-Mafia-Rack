#pragma once

// Tiny read-only PNG decoder sized for the files MiniPng writes:
// 8-bit RGBA, interlace off, no palette, every row uses filter 0 (None),
// and every IDAT holds a single zlib stream whose only deflate blocks are
// BTYPE 0 (stored / uncompressed). Returns false for anything else so
// callers know to swap in a real decoder for arbitrary PNGs.

#include <cstdint>
#include <cstddef>
#include <cstring>
#include <fstream>
#include <ios>
#include <string>
#include <vector>

namespace hem::png {

struct Image {
    std::uint32_t width  = 0;
    std::uint32_t height = 0;
    // RGBA tightly packed, row-major, no padding.
    std::vector<std::uint8_t> pixels;
};

namespace detail {

inline std::uint32_t be32(const std::uint8_t* p) {
    return (static_cast<std::uint32_t>(p[0]) << 24) |
           (static_cast<std::uint32_t>(p[1]) << 16) |
           (static_cast<std::uint32_t>(p[2]) <<  8) |
           (static_cast<std::uint32_t>(p[3]));
}

inline bool readFile(const std::string& path, std::vector<std::uint8_t>& out) {
    std::ifstream f(path, std::ios::binary | std::ios::ate);
    if (!f) return false;
    const std::streamsize sz = f.tellg();
    if (sz <= 0) return false;
    f.seekg(0);
    out.resize(static_cast<std::size_t>(sz));
    f.read(reinterpret_cast<char*>(out.data()), sz);
    return static_cast<std::streamsize>(out.size()) == sz;
}

// Unpack a zlib stream that only uses stored (BTYPE 0) blocks. Returns
// the raw concatenated byte stream.
inline bool inflateStoredOnly(const std::uint8_t* src, std::size_t n,
                              std::vector<std::uint8_t>& out) {
    if (n < 2) return false;
    // zlib header: 0x78 0x01/0x5E/0x9C/0xDA (CMF/FLG). We only check CMF==0x78.
    if (src[0] != 0x78) return false;
    std::size_t i = 2;              // skip CMF+FLG
    std::size_t endData = n - 4;    // last 4 bytes are the Adler-32
    while (i < endData) {
        if (i >= endData) return false;
        const std::uint8_t header = src[i++];
        const bool isLast         = (header & 0x01) != 0;
        const std::uint8_t btype  = static_cast<std::uint8_t>((header >> 1) & 0x03);
        if (btype != 0) return false;   // only stored blocks supported here
        if (i + 4 > endData) return false;
        const std::uint16_t len  = static_cast<std::uint16_t>(
            src[i] | (static_cast<std::uint16_t>(src[i + 1]) << 8));
        const std::uint16_t nlen = static_cast<std::uint16_t>(
            src[i + 2] | (static_cast<std::uint16_t>(src[i + 3]) << 8));
        if (static_cast<std::uint16_t>(~len) != nlen) return false;
        i += 4;
        if (i + len > endData) return false;
        out.insert(out.end(), src + i, src + i + len);
        i += len;
        if (isLast) break;
    }
    return true;
}

} // namespace detail

inline bool load(const std::string& path, Image& img) {
    std::vector<std::uint8_t> raw;
    if (!detail::readFile(path, raw)) return false;
    if (raw.size() < 8 + 25) return false;
    static const std::uint8_t kSig[8] = {0x89,0x50,0x4E,0x47,0x0D,0x0A,0x1A,0x0A};
    if (std::memcmp(raw.data(), kSig, 8) != 0) return false;

    std::size_t pos = 8;
    bool haveIhdr = false;
    std::vector<std::uint8_t> idat;
    while (pos + 12 <= raw.size()) {
        const std::uint32_t len  = detail::be32(&raw[pos]);
        const std::uint8_t* tag  = &raw[pos + 4];
        if (pos + 8 + len + 4 > raw.size()) return false;
        const std::uint8_t* data = &raw[pos + 8];
        if (std::memcmp(tag, "IHDR", 4) == 0) {
            if (len != 13) return false;
            img.width  = detail::be32(data);
            img.height = detail::be32(data + 4);
            const std::uint8_t bitDepth = data[8];
            const std::uint8_t colorT   = data[9];
            const std::uint8_t compress = data[10];
            const std::uint8_t filterM  = data[11];
            const std::uint8_t interlac = data[12];
            if (bitDepth != 8 || colorT != 6 || compress != 0 || filterM != 0 ||
                interlac != 0) {
                return false;
            }
            haveIhdr = true;
        } else if (std::memcmp(tag, "IDAT", 4) == 0) {
            idat.insert(idat.end(), data, data + len);
        } else if (std::memcmp(tag, "IEND", 4) == 0) {
            break;
        }
        pos += 8 + len + 4;      // length + tag + data + crc
    }
    if (!haveIhdr || idat.empty()) return false;

    std::vector<std::uint8_t> raster;
    raster.reserve(static_cast<std::size_t>(img.width) *
                   static_cast<std::size_t>(img.height) * 4 + img.height);
    if (!detail::inflateStoredOnly(idat.data(), idat.size(), raster)) return false;

    const std::size_t bytesPerRow = static_cast<std::size_t>(img.width) * 4;
    const std::size_t expected    = (bytesPerRow + 1) *
                                     static_cast<std::size_t>(img.height);
    if (raster.size() != expected) return false;

    img.pixels.resize(bytesPerRow * static_cast<std::size_t>(img.height));
    for (std::uint32_t y = 0; y < img.height; ++y) {
        const std::size_t src = y * (bytesPerRow + 1);
        const std::uint8_t filter = raster[src];
        if (filter != 0) return false;  // only "None" filter supported
        std::memcpy(img.pixels.data() + y * bytesPerRow,
                    raster.data() + src + 1, bytesPerRow);
    }
    return true;
}

} // namespace hem::png
