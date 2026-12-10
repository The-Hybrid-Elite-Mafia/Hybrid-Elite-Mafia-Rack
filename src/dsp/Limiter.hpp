#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace hem::dsp {

// Stereo true-peak brickwall limiter for the master bus.
//
// - Peaks are measured on the signal oversampled 4x (a 128-tap windowed-sinc
//   interpolator), so peaks that fall between samples are caught,
//   not only the samples themselves.
// - The gain path looks ahead: the audio is delayed by latency() frames
//   and the gain starts falling before a peak arrives, ramping down over
//   the look-ahead window. The gain applied to any sample is never more
//   than the gain that sample's peak requires, so the sample peaks never
//   exceed the ceiling: there is no clipping stage.
// - Release is exponential; within 0.005 dB of unity it snaps to
//   unity so the limiter goes fully transparent again.
// - Material that stays under the ceiling passes bit-exact (delayed by
//   latency() frames).
//
// prepare() allocates; process() is real-time safe (no allocation, no
// locks, O(1) amortised per sample).
class TruePeakLimiter {
public:
    static constexpr int kOversample   = 4;
    static constexpr int kTapsPerPhase = 32;
    static constexpr int kGroupDelay   = kTapsPerPhase / 2;   // interpolator delay, frames

    void prepare(double sampleRate,
                 float  ceilingDb   = -1.0f,
                 float  lookaheadMs = 1.5f,
                 float  releaseMs   = 50.0f);

    // Frames the output trails the input by.
    int latency() const noexcept { return delay_; }

    // Clear all history (the next sample is treated as the first).
    void reset() noexcept;

    // In place on two channel buffers of `n` frames.
    void process(float* left, float* right, std::size_t n) noexcept;
    // One stereo frame in place.
    void processFrame(float& left, float& right) noexcept;

    float ceilingLinear() const noexcept { return ceiling_; }
    // Gain being applied right now (1 = no reduction) and the smallest
    // gain applied since the last call (for a gain-reduction meter).
    float currentGain() const noexcept { return static_cast<float>(gain_); }
    float takeMinGain() noexcept;

private:
    float detectPeak(float l, float r) noexcept;

    using Phase = std::array<float, kTapsPerPhase>;
    std::array<Phase, kOversample> taps_{};

    double sr_       = 48000.0;
    float  ceiling_  = 0.891f;
    int    window_   = 72;      // look-ahead window L, frames
    int    delay_    = 0;       // audio delay = (L - 1) + kGroupDelay
    double release_  = 0.0;     // per-sample release coefficient

    // Interpolator history, per channel (newest at histPos_).
    std::array<std::array<float, kTapsPerPhase>, 2> hist_{};
    int histPos_ = 0;

    // Release envelope on the required gain.
    double env_ = 1.0;

    // Sliding minimum over the last L envelope values (monotonic deque in
    // a ring of indices).
    std::vector<double>        minVal_;
    std::vector<std::int64_t>  minIdx_;
    int                        minHead_ = 0, minTail_ = 0, minCap_ = 0;

    // Moving average over the last L minima.
    std::vector<double> avgRing_;
    double              avgSum_ = 0.0;
    int                 avgPos_ = 0;

    // Audio delay lines.
    std::vector<float> delayL_, delayR_;
    int                delayPos_ = 0;

    std::int64_t index_   = 0;
    double       gain_    = 1.0;
    float        minGain_ = 1.0f;
};

} // namespace hem::dsp
