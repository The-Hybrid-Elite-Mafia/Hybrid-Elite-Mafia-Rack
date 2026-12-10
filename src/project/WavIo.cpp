#include "project/WavIo.hpp"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>

namespace hem::project {

namespace {

template <typename T>
void putLe(std::vector<std::uint8_t>& out, T v) {
    for (std::size_t i = 0; i < sizeof(T); ++i)
        out.push_back(static_cast<std::uint8_t>(
            (static_cast<std::uint64_t>(v) >> (8 * i)) & 0xFF));
}

void putTag(std::vector<std::uint8_t>& out, const char tag[4]) {
    out.insert(out.end(), tag, tag + 4);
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

std::vector<std::uint8_t> buildWavBytes(const WavBuffer& buf, WavFormat fmt) {
    std::vector<std::uint8_t> out;
    if (buf.numChannels <= 0 || buf.channels.empty()) return out;
    const std::size_t frames = static_cast<std::size_t>(buf.numFrames());
    for (const auto& c : buf.channels) if (c.size() != frames) return {};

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

    out.reserve(44 + dataBytes);
    putTag(out, "RIFF");
    putLe<std::uint32_t>(out, 36 + dataBytes);
    putTag(out, "WAVE");
    putTag(out, "fmt ");
    putLe<std::uint32_t>(out, 16);
    putLe<std::uint16_t>(out, audioFormat);
    putLe<std::uint16_t>(out, numCh);
    putLe<std::uint32_t>(out, srate);
    putLe<std::uint32_t>(out, avgBps);
    putLe<std::uint16_t>(out, block);
    putLe<std::uint16_t>(out, static_cast<std::uint16_t>(bitsPerSample));
    putTag(out, "data");
    putLe<std::uint32_t>(out, dataBytes);

    unsigned char row[8];
    for (std::size_t i = 0; i < frames; ++i) {
        for (int c = 0; c < buf.numChannels; ++c) {
            const float s = buf.channels[static_cast<std::size_t>(c)][i];
            if (audioFormat == 3) {
                std::memcpy(row, &s, 4);
                out.insert(out.end(), row, row + 4);
            } else if (bitsPerSample == 16) {
                int v = static_cast<int>(std::clamp(s, -1.0f, 1.0f) * 32767.0f);
                out.push_back(static_cast<std::uint8_t>( v        & 0xFF));
                out.push_back(static_cast<std::uint8_t>((v >>  8) & 0xFF));
            } else {
                int v = static_cast<int>(std::clamp(s, -1.0f, 1.0f) * 8388607.0f);
                out.push_back(static_cast<std::uint8_t>( v        & 0xFF));
                out.push_back(static_cast<std::uint8_t>((v >>  8) & 0xFF));
                out.push_back(static_cast<std::uint8_t>((v >> 16) & 0xFF));
            }
        }
    }
    return out;
}

bool writeWav(const std::string& path, const WavBuffer& buf, WavFormat fmt) {
    const std::vector<std::uint8_t> bytes = buildWavBytes(buf, fmt);
    if (bytes.empty()) return false;
    std::ofstream f(path, std::ios::binary);
    if (!f) return false;
    f.write(reinterpret_cast<const char*>(bytes.data()),
            static_cast<std::streamsize>(bytes.size()));
    return static_cast<bool>(f);
}

} // namespace hem::project
