#pragma once

#include <cstdint>
#include <string>

namespace hem {

// Non-destructive clip model. An AudioClip refers to a region of a source
// WAV/float buffer; edits (trim, slip, fade, gain, loop) are parameters
// never baked into the source. A MidiClip holds note data referenced by
// the sequencer. Both share a common timeline placement.
//
// All times are in samples at the project sample rate. The Transport is
// the sole authority on BPM/sample-rate; conversions happen outside.

struct ClipPlacement {
    std::int64_t timelineStartSamples = 0;   // where the clip begins on the master timeline
    std::int64_t lengthSamples        = 0;   // visible length after trim
    std::int64_t sourceOffsetSamples  = 0;   // slip: play source[offset..offset+length]
    float        gainLinear           = 1.0f;
    float        fadeInSamples        = 0.0f;
    float        fadeOutSamples       = 0.0f;
    bool         looped               = false;
};

enum class ClipKind : int { Audio = 0, Midi = 1 };

class AudioClip {
public:
    AudioClip() = default;

    AudioClip(std::string name, int sourceChannels, std::int64_t sourceFrames)
        : name_(std::move(name)),
          sourceChannels_(sourceChannels),
          sourceFrames_(sourceFrames) {}

    const std::string& name() const noexcept        { return name_; }
    void setName(std::string n)                     { name_ = std::move(n); }

    int          sourceChannels() const noexcept    { return sourceChannels_; }
    std::int64_t sourceFrames()   const noexcept    { return sourceFrames_;   }

    const ClipPlacement& placement() const noexcept { return placement_; }
    ClipPlacement&       placement() noexcept       { return placement_; }

    bool contains(std::int64_t timelineSample) const noexcept {
        return timelineSample >= placement_.timelineStartSamples
            && timelineSample <  placement_.timelineStartSamples + placement_.lengthSamples;
    }

    // Map a point on the master timeline into the source buffer domain.
    // Returns -1 if the point lies outside this clip.
    std::int64_t timelineToSource(std::int64_t timelineSample) const noexcept {
        if (!contains(timelineSample)) return -1;
        const std::int64_t rel = timelineSample - placement_.timelineStartSamples;
        if (placement_.looped && sourceFrames_ > 0) {
            const std::int64_t m = (rel + placement_.sourceOffsetSamples) % sourceFrames_;
            return m < 0 ? m + sourceFrames_ : m;
        }
        return rel + placement_.sourceOffsetSamples;
    }

    // Computed gain at a timeline sample, honoring fade-in and fade-out.
    float gainAt(std::int64_t timelineSample) const noexcept {
        if (!contains(timelineSample)) return 0.0f;
        const double rel     = static_cast<double>(timelineSample - placement_.timelineStartSamples);
        const double len     = static_cast<double>(placement_.lengthSamples);
        const double fadeIn  = static_cast<double>(placement_.fadeInSamples);
        const double fadeOut = static_cast<double>(placement_.fadeOutSamples);
        double g = static_cast<double>(placement_.gainLinear);
        if (fadeIn > 0.0 && rel < fadeIn) {
            g *= rel / fadeIn;
        }
        const double fadeOutStart = len - fadeOut;
        if (fadeOut > 0.0 && rel > fadeOutStart) {
            const double t = (len - rel) / fadeOut;
            g *= (t < 0.0 ? 0.0 : t);
        }
        return static_cast<float>(g);
    }

private:
    std::string   name_{};
    int           sourceChannels_ = 0;
    std::int64_t  sourceFrames_   = 0;
    ClipPlacement placement_{};
};

} // namespace hem
