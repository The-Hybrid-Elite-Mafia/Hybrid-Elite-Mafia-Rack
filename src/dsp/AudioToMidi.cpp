#include "dsp/AudioToMidi.hpp"

#include <algorithm>
#include <cmath>

namespace hem::dsp {

void AudioToMidi::init(double sampleRate) {
    sampleRate_ = (sampleRate > 0.0) ? sampleRate : 48000.0;
    onset_.init(sampleRate_, 1024, 256);
    yin_.init(sampleRate_, 2048, 0.15f);
}

std::vector<hem::midi::Note>
AudioToMidi::extract(const float* input, std::size_t numSamples,
                     double bpm, std::int16_t ticksPerQuarter) {
    std::vector<hem::midi::Note> notes;
    lastOnsets_ = onset_.detect(input, numSamples, 1.5f);

    // Ensure a final onset at the end so the last note's length is defined.
    lastOnsets_.push_back(static_cast<std::int64_t>(numSamples));

    const double tickPerSample =
        (bpm * static_cast<double>(ticksPerQuarter)) / (60.0 * sampleRate_);

    const std::size_t analWindow = 2048;

    for (std::size_t i = 0; i + 1 < lastOnsets_.size(); ++i) {
        const std::int64_t s0 = lastOnsets_[i];
        const std::int64_t s1 = lastOnsets_[i + 1];
        const std::size_t  segLen = static_cast<std::size_t>(std::max<std::int64_t>(0, s1 - s0));
        if (segLen < analWindow / 2) continue;

        // Analyze pitch from the middle of the segment.
        const std::size_t mid = static_cast<std::size_t>(s0) + segLen / 3;
        if (mid + analWindow >= numSamples) continue;
        const float hz = yin_.estimate(input + mid, analWindow);
        if (hz <= 0.0f) continue;

        hem::midi::Note n{};
        n.pitch       = hem::midi::hzToMidi(hz);
        n.velocity    = 100;
        n.channel     = 0;
        n.startTick   = static_cast<std::int32_t>(std::round(
                            static_cast<double>(s0) * tickPerSample));
        const std::int32_t endTick = static_cast<std::int32_t>(std::round(
                            static_cast<double>(s1) * tickPerSample));
        n.lengthTicks = std::max(1, endTick - n.startTick);
        notes.push_back(n);
    }

    return notes;
}

} // namespace hem::dsp
