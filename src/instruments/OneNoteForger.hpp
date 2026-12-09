#pragma once

#include "instruments/Sfz.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace hem::instruments {

// 1-Note-to-Full-Instrument Forger.
// Takes one recorded/dropped WAV (mono float32), auto-trims silence,
// detects root pitch via YIN, finds a zero-cross sustain loop, maps the
// sample across the 88-key MIDI range, and emits a standalone .sfz +
// trimmed WAV pair. Supports up to 4 layers (velocity-split).
struct ForgedLayerInput {
    std::string         name;          // user-facing name, e.g. "banjo_pluck_soft"
    std::vector<float>  monoSamples;
    int                 sampleRate = 48000;
    float               silenceDb  = -45.0f; // trim threshold
    std::uint8_t        minVelocity = 0;
    std::uint8_t        maxVelocity = 127;
};

struct ForgedResult {
    bool                  ok = false;
    float                 detectedHz   = -1.0f;
    std::uint8_t          detectedMidi = 0;
    std::vector<SfzRegion> regions;
    std::vector<std::vector<float>> trimmedWavs; // per-layer trimmed audio
};

class OneNoteForger {
public:
    // Forge a .sfz + WAV pack from up to 4 input layers. Writes files to
    // `outDir`: one `<name>_<rootnote>.wav` per layer and `<packName>.sfz`.
    ForgedResult forge(const std::vector<ForgedLayerInput>& layers,
                       const std::string& outDir,
                       const std::string& packName,
                       int minMidi = 24,
                       int maxMidi = 107);

    // Shared helpers (exposed for testing).
    static std::pair<std::int64_t, std::int64_t>
    autoTrim(const float* samples, std::int64_t n, float silenceDb);

    // Pick a loop window inside [s..e] whose start and end lie on zero
    // crossings. Returns (loopStart, loopEnd) absolute offsets.
    static std::pair<std::int64_t, std::int64_t>
    pickZeroCrossLoop(const float* samples, std::int64_t s, std::int64_t e,
                      int sampleRate, float rootHz);
};

} // namespace hem::instruments
