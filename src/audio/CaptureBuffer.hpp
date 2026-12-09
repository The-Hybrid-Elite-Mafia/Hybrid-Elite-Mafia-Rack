#pragma once

#include "daw/Timeline.hpp"
#include "daw/Transport.hpp"

#include <atomic>
#include <cstddef>
#include <memory>
#include <mutex>
#include <vector>

namespace hem::audio {

// Deinterleaved input capture. The audio thread calls `pushInput()`
// each block with the current input frames; it only actually appends
// when `armed_` is true. The UI thread calls `commitToTimeline()` to
// move the accumulated audio onto a track as a clip. The capture
// buffer grows unbounded during a take; drain happens at stop.
class CaptureBuffer {
public:
    explicit CaptureBuffer(int sampleRate);

    int  sampleRate()      const noexcept { return sampleRate_; }
    bool armed()           const noexcept { return armed_.load(std::memory_order_acquire); }
    void setArmed(bool a)        noexcept { armed_.store(a, std::memory_order_release); }

    // Called from the audio thread. `inInterleaved` may be null (no input),
    // in which case nothing is appended. Appends only when `armed_` is set.
    void pushInput(const float* inInterleaved, std::size_t numFrames,
                   int inputChannels);

    // Called from the UI thread. Moves every sample buffered so far onto
    // `timeline.track(trackIdx)` as a clip starting at `startSample`.
    // After the move the capture buffer is empty and ready for the next take.
    // Returns the number of frames committed (0 if nothing to commit).
    std::int64_t commitToTimeline(hem::Timeline& timeline,
                                  int             trackIdx,
                                  std::int64_t    startSample);

    // Discard any buffered audio without committing (used on NEW).
    void discard();

    // Current capture length, in frames, as of this call.
    std::int64_t framesCaptured() const;

    // Transport-edge commit helper. Call once per UI frame; returns the
    // number of frames that were auto-committed onto `timeline.track(trackIdx)`
    // when the transport transitions from Recording to any other state.
    // When there is no transition, nothing happens and 0 is returned.
    // `trackIdx` is clamped to a valid track; if the timeline has no tracks,
    // one named "REC" is added.
    std::int64_t onTransportEdge(hem::Transport::State now,
                                 hem::Timeline&        timeline,
                                 int                   trackIdx,
                                 std::int64_t          startSample);

private:
    int                               sampleRate_;
    std::atomic<bool>                 armed_{false};
    mutable std::mutex                mu_;
    std::vector<std::vector<float>>   channels_;   // [ch][frame], ch count fixed at first push
    hem::Transport::State             lastState_ = hem::Transport::State::Stopped;
};

} // namespace hem::audio
