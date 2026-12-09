#pragma once

#include "instruments/Sampler.hpp"

#include <string>
#include <vector>

namespace hem::instruments {

// Minimal SFZ support. Covers the opcodes the 1-Note Forger emits and a
// defensive subset of common packs: lokey, hikey, lovel, hivel, pitch_keycenter,
// sample, loop_mode, loop_start, loop_end, volume (dB), tune (cents).
struct SfzRegion {
    std::string sample;       // path relative to the .sfz file
    int   loKey = 0;
    int   hiKey = 127;
    int   loVel = 0;
    int   hiVel = 127;
    int   pitchKeyCenter = 60;
    bool  loopEnabled = false;
    std::int64_t loopStart = 0;
    std::int64_t loopEnd   = 0;
    float volumeDb  = 0.0f;
    int   tuneCents = 0;
};

class SfzInstrument {
public:
    bool parseString(const std::string& sfzText);
    bool loadFromFile(const std::string& path);
    const std::vector<SfzRegion>& regions() const noexcept { return regions_; }

    // Write an SFZ file whose regions are `regions`.
    static bool writeSfz(const std::string& path, const std::vector<SfzRegion>& regions);

    // Build a `Sampler`-ready layer list from regions; caller supplies a
    // loader to materialize each region's WAV into floats.
    // The loader takes a relative path and returns (ok, numChannels, sampleRate, samples).
    struct LoadedWav {
        bool               ok = false;
        int                numChannels = 1;
        int                sampleRate  = 48000;
        std::vector<float> samples;
    };

    std::vector<SampleLayer>
    buildLayers(const std::string& basePath,
                LoadedWav (*loader)(const std::string& absPath)) const;

private:
    std::vector<SfzRegion> regions_{};
};

} // namespace hem::instruments
