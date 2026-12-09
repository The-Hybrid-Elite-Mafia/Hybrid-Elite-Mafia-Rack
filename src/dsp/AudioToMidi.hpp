#pragma once

#include "dsp/Onset.hpp"
#include "dsp/Yin.hpp"
#include "midi/MidiFile.hpp"
#include "midi/MidiNote.hpp"

#include <cstdint>
#include <vector>

namespace hem::dsp {

// Monophonic audio-to-MIDI extractor: spectral-flux onsets split the
// signal into note segments, YIN picks the fundamental, the segment is
// quantized to a MIDI pitch. The result is a vector of hem::midi::Note
// anchored to real sample times; we then convert to ticks given a BPM
// and tick resolution.
class AudioToMidi {
public:
    AudioToMidi() = default;
    AudioToMidi(double sampleRate) { init(sampleRate); }

    void init(double sampleRate);

    // Analyze `input`. Returns raw Notes with startTick/lengthTicks set at
    // the supplied BPM + ticksPerQuarter resolution.
    std::vector<hem::midi::Note>
    extract(const float* input, std::size_t numSamples,
            double bpm = 120.0,
            std::int16_t ticksPerQuarter = hem::midi::kTicksPerQuarter);

    const std::vector<std::int64_t>& lastOnsetSamples() const noexcept {
        return lastOnsets_;
    }

private:
    double      sampleRate_ = 48000.0;
    Onset       onset_{};
    Yin         yin_{};
    std::vector<std::int64_t> lastOnsets_{};
};

} // namespace hem::dsp
