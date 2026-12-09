#include "project/WavIo.hpp"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>

namespace hem::project {

namespace {

template <typename T>
void writeLe(std::ofstream& f, T v) {
    unsigned char buf[sizeof(T)];
    for (std::size_t i = 0; i < sizeof(T); ++i)
        buf[i] = static_cast<unsigned char>((static_cast<std::uint64_t>(v) >> (8 * i)) & 0xFF);
    f.write(reinterpret_cast<const char*>(buf), sizeof(T));
}

template <typename T>
bool readLe(std::ifstream& f, T& out) {
    unsigned char buf[sizeof(T)];
    f.read(reinterpret_cast<char*>(buf), sizeof(T));
    if (f.gcount() != static_cast<std::streamsize>(sizeof(T))) return false;
    std::uint64_t v = 0;
    for (std::size_t i = 0; i < sizeof(T); ++i)
        v |= static_cast<std::uint64_t>(buf[i]) << (8 * i);
    out = static_cast<T>(v);
    return true;
}

bool matchTag(const char* tag, const char ref[4]) {
    return tag[0] == ref[0] && tag[1] == ref[1] && tag[2] == ref[2] && tag[3] == ref[3];
}

} // namespace

WavBuffer readWav(const std::string& path) {
    WavBuffer out{};
    std::ifstream f(path, std::ios::binary);
    if (!f) return out;

    char riff[4];
    f.read(riff, 4);
    if (f.gcount() != 4 || !matchTag(riff, "RIFF")) return out;

    std::uint32_t riffSize = 0;
    if (!readLe(f, riffSize)) return out;

    char wave[4];
    f.read(wave, 4);
    if (f.gcount() != 4 || !matchTag(wave, "WAVE")) return out;

    std::uint16_t audioFormat   = 0;
    std::uint16_t numChannels   = 0;
    std::uint32_t sampleRate    = 0;
    std::uint16_t bitsPerSample = 0;
    std::vector<unsigned char> pcm;
    bool haveFmt = false, haveData = false;

    while (f.good() && !(haveFmt && haveData)) {
        char tag[4];
        f.read(tag, 4);
        if (f.gcount() != 4) break;
        std::uint32_t chunkSize = 0;
        if (!readLe(f, chunkSize)) break;

        if (matchTag(tag, "fmt ")) {
            const std::streampos chunkStart = f.tellg();
            std::uint32_t avgBps = 0;
            std::uint16_t blockAlign = 0;
            if (!readLe(f, audioFormat))   return out;
            if (!readLe(f, numChannels))   return out;
            if (!readLe(f, sampleRate))    return out;
            if (!readLe(f, avgBps))        return out;
            if (!readLe(f, blockAlign))    return out;
            if (!readLe(f, bitsPerSample)) return out;
            f.seekg(chunkStart + static_cast<std::streamoff>(chunkSize));
            haveFmt = true;
        } else if (matchTag(tag, "data")) {
            pcm.resize(chunkSize);
            f.read(reinterpret_cast<char*>(pcm.data()),
                   static_cast<std::streamsize>(chunkSize));
            if (static_cast<std::uint32_t>(f.gcount()) != chunkSize) return out;
            if (chunkSize & 1u) f.seekg(1, std::ios::cur); // pad
            haveData = true;
        } else {
            // Skip unknown chunk, honoring RIFF 2-byte alignment.
            f.seekg(chunkSize + (chunkSize & 1u), std::ios::cur);
        }
    }

    if (!haveFmt || !haveData || numChannels == 0 || sampleRate == 0) return out;

    out.sampleRate  = static_cast<int>(sampleRate);
    out.numChannels = numChannels;
    out.channels.assign(numChannels, {});
    const std::size_t bytesPerSample = static_cast<std::size_t>(bitsPerSample / 8);
    if (bytesPerSample == 0) return WavBuffer{};
    const std::size_t totalFrames = pcm.size() / (bytesPerSample * numChannels);

    for (auto& c : out.channels) c.resize(totalFrames, 0.0f);

    for (std::size_t frame = 0; frame < totalFrames; ++frame) {
        for (int c = 0; c < numChannels; ++c) {
            const std::size_t off = (frame * numChannels + c) * bytesPerSample;
            float sample = 0.0f;
            if (audioFormat == 1 && bitsPerSample == 16) {
                std::int16_t i16 = 0;
                std::memcpy(&i16, pcm.data() + off, 2);
                sample = static_cast<float>(i16) / 32768.0f;
            } else if (audioFormat == 1 && bitsPerSample == 24) {
                std::int32_t v = (static_cast<std::int32_t>(pcm[off + 0]))       |
                                 (static_cast<std::int32_t>(pcm[off + 1]) << 8)  |
                                 (static_cast<std::int32_t>(pcm[off + 2]) << 16);
                if (v & 0x800000) v |= static_cast<std::int32_t>(0xFF000000);
                sample = static_cast<float>(v) / 8388608.0f;
            } else if (audioFormat == 3 && bitsPerSample == 32) {
                std::memcpy(&sample, pcm.data() + off, 4);
            } else {
                return WavBuffer{}; // unsupported combo
            }
            out.channels[c][frame] = sample;
        }
    }
    return out;
}

bool writeWav(const std::string& path, const WavBuffer& buf, WavFormat fmt) {
    if (buf.numChannels <= 0 || buf.channels.empty()) return false;
    const std::size_t frames = static_cast<std::size_t>(buf.numFrames());
    for (const auto& c : buf.channels) if (c.size() != frames) return false;

    int bitsPerSample = 32;
    std::uint16_t audioFormat = 3;
    switch (fmt) {
        case WavFormat::Pcm16:   bitsPerSample = 16; audioFormat = 1; break;
        case WavFormat::Pcm24:   bitsPerSample = 24; audioFormat = 1; break;
        case WavFormat::Float32: bitsPerSample = 32; audioFormat = 3; break;
    }
    const std::uint16_t numCh  = static_cast<std::uint16_t>(buf.numChannels);
    const std::uint32_t srate  = static_cast<std::uint32_t>(buf.sampleRate);
    const std::uint16_t block  = static_cast<std::uint16_t>(numCh * (bitsPerSample / 8));
    const std::uint32_t avgBps = srate * block;
    const std::uint32_t dataBytes = static_cast<std::uint32_t>(frames * block);

    std::ofstream f(path, std::ios::binary);
    if (!f) return false;

    f.write("RIFF", 4);
    writeLe<std::uint32_t>(f, 36 + dataBytes);
    f.write("WAVE", 4);
    f.write("fmt ", 4);
    writeLe<std::uint32_t>(f, 16);
    writeLe<std::uint16_t>(f, audioFormat);
    writeLe<std::uint16_t>(f, numCh);
    writeLe<std::uint32_t>(f, srate);
    writeLe<std::uint32_t>(f, avgBps);
    writeLe<std::uint16_t>(f, block);
    writeLe<std::uint16_t>(f, static_cast<std::uint16_t>(bitsPerSample));
    f.write("data", 4);
    writeLe<std::uint32_t>(f, dataBytes);

    std::vector<unsigned char> row(static_cast<std::size_t>(block));
    for (std::size_t i = 0; i < frames; ++i) {
        for (int c = 0; c < buf.numChannels; ++c) {
            const float s = buf.channels[static_cast<std::size_t>(c)][i];
            const std::size_t off = static_cast<std::size_t>(c) * static_cast<std::size_t>(bitsPerSample / 8);
            if (audioFormat == 3) {
                std::memcpy(row.data() + off, &s, 4);
            } else if (bitsPerSample == 16) {
                int v = static_cast<int>(std::clamp(s, -1.0f, 1.0f) * 32767.0f);
                row[off + 0] = static_cast<unsigned char>( v        & 0xFF);
                row[off + 1] = static_cast<unsigned char>((v >>  8) & 0xFF);
            } else {
                int v = static_cast<int>(std::clamp(s, -1.0f, 1.0f) * 8388607.0f);
                row[off + 0] = static_cast<unsigned char>( v        & 0xFF);
                row[off + 1] = static_cast<unsigned char>((v >>  8) & 0xFF);
                row[off + 2] = static_cast<unsigned char>((v >> 16) & 0xFF);
            }
        }
        f.write(reinterpret_cast<const char*>(row.data()), static_cast<std::streamsize>(block));
    }
    return static_cast<bool>(f);
}

} // namespace hem::project
