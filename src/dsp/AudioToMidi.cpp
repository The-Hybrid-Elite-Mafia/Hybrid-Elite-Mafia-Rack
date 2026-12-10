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

    // The clip usually starts already sounding (the first note has no
    // silence-to-onset edge for the detector to catch), so seed a boundary
    // at sample 0 -- otherwise the first note is never bounded and is lost.
    const std::size_t analWindow = 2048;
    if (lastOnsets_.empty() ||
        lastOnsets_.front() > static_cast<std::int64_t>(analWindow))
        lastOnsets_.insert(lastOnsets_.begin(), 0);

    // Ensure a final onset at the end so the last note's length is defined.
    lastOnsets_.push_back(static_cast<std::int64_t>(numSamples));

    const double tickPerSample =
        (bpm * static_cast<double>(ticksPerQuarter)) / (60.0 * sampleRate_);

    // Skip the attack transient so pitch is read from the sustain, not the
    // noisy onset edge (the attack mis-pitches to a high partial).
    const std::size_t attackSkip = analWindow / 2;
    // A segment whose analysis window is quieter than this is a gap between
    // notes, not a note: do not emit a (garbage-pitched) note for it.
    const float kSilenceRms = 0.01f;  // ~ -40 dBFS

    for (std::size_t i = 0; i + 1 < lastOnsets_.size(); ++i) {
        const std::int64_t s0 = lastOnsets_[i];
        const std::int64_t s1 = lastOnsets_[i + 1];
        const std::size_t  segLen = static_cast<std::size_t>(std::max<std::int64_t>(0, s1 - s0));
        if (segLen < analWindow / 2) continue;

        // Gather YIN estimates from a few frames across the sustain and take
        // the median, so one bad frame (attack, release, a dropout) cannot
        // throw the whole note an octave off.
        float hzEst[3] = {-1.0f, -1.0f, -1.0f};
        int   voiced = 0;
        double bestRms = 0.0;
        for (int k = 0; k < 3; ++k) {
            const std::size_t off = static_cast<std::size_t>(s0) + attackSkip +
                                    (segLen > attackSkip ? (segLen - attackSkip) * k / 4 : 0);
            if (off + analWindow >= numSamples) break;
            if (static_cast<std::int64_t>(off + analWindow) > s1) break;
            double acc = 0.0;
            for (std::size_t j = 0; j < analWindow; ++j) {
                const double v = static_cast<double>(input[off + j]);
                acc += v * v;
            }
            const double rms = std::sqrt(acc / static_cast<double>(analWindow));
            bestRms = std::max(bestRms, rms);
            const float hz = yin_.estimate(input + off, analWindow);
            if (hz > 0.0f) hzEst[voiced++] = hz;
        }
        if (bestRms < static_cast<double>(kSilenceRms)) continue;  // gap, not a note
        if (voiced == 0) continue;                                 // unpitched

        // Median of the (at most 3) voiced frames via a tiny bounded sort.
        for (int a = 0; a < voiced; ++a)
            for (int b = a + 1; b < voiced; ++b)
                if (hzEst[b] < hzEst[a]) std::swap(hzEst[a], hzEst[b]);
        const float hz = hzEst[voiced / 2];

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
