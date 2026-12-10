#include "dsp/Wsola.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace hem::dsp {

void Wsola::init(double sampleRate, std::size_t frameSize, std::size_t hopSynth,
                 std::size_t searchRadius) {
    sampleRate_   = (sampleRate > 0.0) ? sampleRate : 48000.0;
    frame_        = frameSize;
    hopSynth_     = hopSynth;
    searchRadius_ = searchRadius;
    window_.init(WindowType::Hann, frame_);
}

std::vector<float> Wsola::process(const float* input, std::size_t numSamples,
                                  float stretch) {
    if (numSamples < frame_ || stretch <= 0.0f) return {};

    const double hopAnal = static_cast<double>(hopSynth_) / static_cast<double>(stretch);
    const std::size_t outputLen = static_cast<std::size_t>(
        std::ceil(static_cast<double>(numSamples) * static_cast<double>(stretch)) + static_cast<double>(frame_));

    std::vector<float> output(outputLen, 0.0f);
    std::vector<float> normalizer(outputLen, 0.0f);

    // Target region: the previously written frame's tail that the new
    // frame should continue from, so the join sounds continuous.
    std::vector<float> target(frame_, 0.0f);

    double        analPosFloat = 0.0;
    std::size_t   writePos     = 0;

    while (true) {
        const std::size_t analIdeal = static_cast<std::size_t>(std::round(analPosFloat));
        if (analIdeal + frame_ >= numSamples) break;

        // Search for the best-matching offset within +/- searchRadius around
        // the ideal analysis point, using cross-correlation against target.
        std::int64_t  bestOffset = 0;
        double        bestScore  = -1e30;
        const std::int64_t lo = -static_cast<std::int64_t>(searchRadius_);
        const std::int64_t hi =  static_cast<std::int64_t>(searchRadius_);

        if (writePos > 0) {
            for (std::int64_t off = lo; off <= hi; ++off) {
                const std::int64_t idx = static_cast<std::int64_t>(analIdeal) + off;
                if (idx < 0 || static_cast<std::size_t>(idx) + frame_ > numSamples) continue;
                double score = 0.0;
                for (std::size_t i = 0; i < frame_; ++i)
                    score += static_cast<double>(input[static_cast<std::size_t>(idx) + i]) *
                             static_cast<double>(target[i]);
                if (score > bestScore) { bestScore = score; bestOffset = off; }
            }
        }

        const std::size_t analPos = static_cast<std::size_t>(
            std::max<std::int64_t>(0, static_cast<std::int64_t>(analIdeal) + bestOffset));
        if (analPos + frame_ > numSamples) break;

        for (std::size_t i = 0; i < frame_; ++i) {
            const float sample = input[analPos + i] * window_.value(i);
            const std::size_t outIdx = writePos + i;
            if (outIdx >= output.size()) break;
            output[outIdx]     += sample;
            normalizer[outIdx] += window_.value(i);
        }

        // The next synthesis frame will overlap starting at writePos + hopSynth.
        // Store the overlap region as our new alignment target.
        for (std::size_t i = 0; i < frame_; ++i) {
            const std::size_t srcIdx = analPos + hopSynth_ + i;
            target[i] = (srcIdx < numSamples) ? input[srcIdx] : 0.0f;
        }

        writePos      += hopSynth_;
        analPosFloat  += hopAnal;
        if (writePos + frame_ >= output.size()) break;
    }

    // Normalize to compensate for window overlap.
    for (std::size_t i = 0; i < output.size(); ++i) {
        if (normalizer[i] > 1e-8f) output[i] /= normalizer[i];
    }
    const std::size_t trimLen = writePos + frame_;
    if (trimLen < output.size()) output.resize(trimLen);
    return output;
}

} // namespace hem::dsp
