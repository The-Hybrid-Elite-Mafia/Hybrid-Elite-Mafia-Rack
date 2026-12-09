#include "instruments/OneNoteForger.hpp"
#include "core/DbHelpers.hpp"
#include "dsp/Yin.hpp"
#include "midi/MidiNote.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>

namespace hem::instruments {

namespace {

bool writePcmFloatWav(const std::string& path, const std::vector<float>& samples,
                      int sampleRate) {
    // Minimal 32-bit IEEE float mono WAV (format 3).
    std::ofstream f(path, std::ios::binary);
    if (!f) return false;
    const std::uint32_t dataBytes = static_cast<std::uint32_t>(samples.size() * sizeof(float));
    const std::uint32_t fmtSize   = 16;
    const std::uint32_t riffSize  = 4 + (8 + fmtSize) + (8 + dataBytes);

    auto writeLE = [&](auto v) {
        char buf[sizeof(v)];
        for (std::size_t i = 0; i < sizeof(v); ++i)
            buf[i] = static_cast<char>((v >> (8 * i)) & 0xFF);
        f.write(buf, sizeof(v));
    };

    f.write("RIFF", 4);
    writeLE(riffSize);
    f.write("WAVE", 4);
    f.write("fmt ", 4);
    writeLE(fmtSize);
    writeLE(static_cast<std::uint16_t>(3));       // IEEE float
    writeLE(static_cast<std::uint16_t>(1));       // channels
    writeLE(static_cast<std::uint32_t>(sampleRate));
    writeLE(static_cast<std::uint32_t>(sampleRate * static_cast<int>(sizeof(float))));
    writeLE(static_cast<std::uint16_t>(sizeof(float)));
    writeLE(static_cast<std::uint16_t>(32));
    f.write("data", 4);
    writeLE(dataBytes);
    f.write(reinterpret_cast<const char*>(samples.data()),
            static_cast<std::streamsize>(dataBytes));
    return static_cast<bool>(f);
}

} // namespace

std::pair<std::int64_t, std::int64_t>
OneNoteForger::autoTrim(const float* samples, std::int64_t n, float silenceDb) {
    const float threshold = hem::dbToLinear(silenceDb);
    std::int64_t s = 0, e = n - 1;
    while (s < n && std::fabs(samples[s]) < threshold) ++s;
    while (e > s && std::fabs(samples[e]) < threshold) --e;
    if (e < s) return {0, n};
    return {s, e};
}

std::pair<std::int64_t, std::int64_t>
OneNoteForger::pickZeroCrossLoop(const float* samples, std::int64_t s, std::int64_t e,
                                 int sampleRate, float rootHz) {
    if (rootHz <= 0.0f || e - s < 32) return {s, e};
    const std::int64_t period = static_cast<std::int64_t>(
        std::round(static_cast<double>(sampleRate) / static_cast<double>(rootHz)));
    if (period < 4) return {s, e};

    // Find first positive-going zero cross >= s + 10% of the sample.
    const std::int64_t loopMin = s + (e - s) / 10;
    std::int64_t loopStart = loopMin;
    for (std::int64_t i = loopMin; i + 1 < e; ++i) {
        if (samples[i] <= 0.0f && samples[i + 1] > 0.0f) { loopStart = i + 1; break; }
    }

    // End the loop an integer number of periods later and then ride that
    // out to the next positive-going zero cross.
    std::int64_t loopEnd = loopStart + 8 * period;
    if (loopEnd >= e) loopEnd = loopStart + period * std::max<std::int64_t>(1, (e - loopStart) / period - 1);
    if (loopEnd >= e) loopEnd = e - 1;
    for (std::int64_t i = loopEnd; i + 1 < e; ++i) {
        if (samples[i] <= 0.0f && samples[i + 1] > 0.0f) { loopEnd = i + 1; break; }
    }
    if (loopEnd <= loopStart) loopEnd = std::min(e, loopStart + period);
    return {loopStart, loopEnd};
}

ForgedResult OneNoteForger::forge(const std::vector<ForgedLayerInput>& layers,
                                  const std::string& outDir,
                                  const std::string& packName,
                                  int minMidi, int maxMidi) {
    ForgedResult result{};
    if (layers.empty() || layers.size() > 4) return result;
    std::filesystem::create_directories(outDir);

    hem::dsp::Yin yin;

    for (const auto& L : layers) {
        if (L.monoSamples.empty()) return result;
        auto [s, e] = autoTrim(L.monoSamples.data(),
                               static_cast<std::int64_t>(L.monoSamples.size()),
                               L.silenceDb);
        if (e - s < 2048) { s = 0; e = static_cast<std::int64_t>(L.monoSamples.size()) - 1; }

        yin.init(static_cast<double>(L.sampleRate), 2048, 0.15f);
        const std::int64_t midPos = s + (e - s) / 2;
        const float hz = (midPos + 2048 < static_cast<std::int64_t>(L.monoSamples.size()))
            ? yin.estimate(L.monoSamples.data() + midPos, 2048)
            : -1.0f;
        if (hz <= 0.0f) return result;

        if (result.detectedHz < 0.0f) {
            result.detectedHz   = hz;
            result.detectedMidi = hem::midi::hzToMidi(hz);
        }

        std::vector<float> trimmed(L.monoSamples.begin() + s,
                                   L.monoSamples.begin() + e + 1);
        result.trimmedWavs.push_back(trimmed);

        auto [ls, le] = pickZeroCrossLoop(trimmed.data(), 0,
                                          static_cast<std::int64_t>(trimmed.size()) - 1,
                                          L.sampleRate, hz);

        const std::uint8_t root = hem::midi::hzToMidi(hz);
        const std::string wavName = L.name + "_" + std::to_string(root) + ".wav";
        const std::string wavPath = outDir + "/" + wavName;
        if (!writePcmFloatWav(wavPath, trimmed, L.sampleRate)) return result;

        SfzRegion r{};
        r.sample         = wavName;
        r.loKey          = std::clamp(minMidi, 0, 127);
        r.hiKey          = std::clamp(maxMidi, 0, 127);
        r.loVel          = L.minVelocity;
        r.hiVel          = L.maxVelocity;
        r.pitchKeyCenter = root;
        r.loopEnabled    = true;
        r.loopStart      = ls;
        r.loopEnd        = le;
        r.volumeDb       = 0.0f;
        r.tuneCents      = 0;
        result.regions.push_back(r);
    }

    const std::string sfzPath = outDir + "/" + packName + ".sfz";
    if (!SfzInstrument::writeSfz(sfzPath, result.regions)) return result;
    result.ok = true;
    return result;
}

} // namespace hem::instruments
