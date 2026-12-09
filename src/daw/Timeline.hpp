#pragma once

#include "daw/Clip.hpp"

#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

namespace hem {

// Owned, deinterleaved float audio backing an AudioClip.
struct SourceBuffer {
    int                               sampleRate   = 0;
    int                               numChannels  = 0;
    std::vector<std::vector<float>>   channels;    // [ch][frame]

    std::int64_t frames() const noexcept {
        return channels.empty()
             ? 0
             : static_cast<std::int64_t>(channels[0].size());
    }
};

struct ClipOnTimeline {
    std::shared_ptr<SourceBuffer> source;
    AudioClip                      clip;
};

class Track {
public:
    Track() = default;
    explicit Track(std::string name) : name_(std::move(name)) {}

    const std::string& name() const noexcept { return name_; }
    void setName(std::string n)              { name_ = std::move(n); }

    float gain()    const noexcept { return gain_;   }
    float pan()     const noexcept { return pan_;    }
    bool  mute()    const noexcept { return mute_;   }
    bool  solo()    const noexcept { return solo_;   }
    bool  armed()   const noexcept { return armed_;  }
    void  setGain (float g)        { gain_  = g; }
    void  setPan  (float p)        { pan_   = p; }  // -1 L .. +1 R
    void  setMute (bool  m)        { mute_  = m; }
    void  setSolo (bool  s)        { solo_  = s; }
    void  setArmed(bool  a)        { armed_ = a; }

    const std::vector<ClipOnTimeline>& clips() const noexcept { return clips_; }
    std::vector<ClipOnTimeline>&       clips()       noexcept { return clips_; }

    void addClip(std::shared_ptr<SourceBuffer> src, ClipPlacement place,
                 std::string name = "clip");

private:
    std::string                 name_{};
    float                       gain_  = 1.0f;
    float                       pan_   = 0.0f;
    bool                        mute_  = false;
    bool                        solo_  = false;
    bool                        armed_ = false;
    std::vector<ClipOnTimeline> clips_;
};

// Multi-track audio timeline. The sample rate is fixed at construction
// (project sample rate). Render pulls a block starting at an absolute
// timeline sample; it is safe to call from the audio thread as long as
// no other thread mutates tracks/clips concurrently.
class Timeline {
public:
    explicit Timeline(int sampleRate = 48000);

    int sampleRate() const noexcept { return sampleRate_; }

    int   numTracks() const noexcept { return static_cast<int>(tracks_.size()); }
    Track&       track(int idx)       { return tracks_[static_cast<std::size_t>(idx)]; }
    const Track& track(int idx) const { return tracks_[static_cast<std::size_t>(idx)]; }

    // Allocate a new track; returns its index.
    int addTrack(std::string name = "Track");

    // Import a WAV file onto `trackIdx` starting at `startSample` on the
    // master timeline. Returns true if the WAV loaded; the owned source
    // buffer is cached on the clip.
    bool importWav(int trackIdx, const std::string& wavPath,
                   std::int64_t startSample, float clipGain = 1.0f);

    // Render `numFrames` of stereo audio starting at absolute timeline
    // sample `tlStart` into interleaved `outStereo` (size >= 2*numFrames).
    // Any pre-existing content in `outStereo` is overwritten.
    void renderBlock(std::int64_t tlStart, int numFrames,
                     float* outStereo) const noexcept;

    // True if any track is solo-ed (used by renderBlock to gate others).
    bool anyTrackSoloed() const noexcept;

private:
    int                 sampleRate_;
    std::vector<Track>  tracks_;
};

} // namespace hem
