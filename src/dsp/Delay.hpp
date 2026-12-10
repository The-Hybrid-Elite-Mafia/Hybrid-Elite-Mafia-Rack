#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace hem::dsp {

// Stereo feedback delay used as the Send B return bus. Fed by the summed
// Send B signal from every channel; its wet output is mixed back into the
// master pre-limiter, scaled by the Delay-return strip fader.
//
// A ping-pong feedback (left feeds right and vice versa) gives the return
// stereo width; a one-pole low-pass in the feedback path keeps repeats
// from getting brighter as they stack. The delay time and feedback are
// fixed studio-return values (not UI knobs in this build); the channel
// Send B knob sets how much of each channel is fed in.
//
// Threading: prepare() allocates (UI/ctor thread). process()/active()/
// reset() are audio-thread, allocation-free and lock-free. active() stays
// true while repeats are still audible after the input stops, so idle
// channels cost nothing once the tail has rung out.
class DelayReturn {
public:
    void prepare(double sampleRate) {
        sr_ = (sampleRate > 0.0) ? sampleRate : 48000.0;
        const std::size_t len =
            static_cast<std::size_t>(sr_ * 0.5) + 4;   // up to 500 ms
        bufL_.assign(len, 0.0f);
        bufR_.assign(len, 0.0f);
        write_   = 0;
        delay_   = static_cast<std::size_t>(sr_ * 0.375);  // 375 ms repeat
        if (delay_ >= len) delay_ = len - 1;
        lpL_ = lpR_ = 0.0f;
        tail_ = 0;
        reset();
    }

    void reset() noexcept {
        std::fill(bufL_.begin(), bufL_.end(), 0.0f);
        std::fill(bufR_.begin(), bufR_.end(), 0.0f);
        lpL_ = lpR_ = 0.0f;
        tail_ = 0;
    }

    bool active() const noexcept { return tail_ > 0; }

    // One stereo frame: push (inL,inR) in, read the wet repeats out.
    void process(float inL, float inR, float& outL, float& outR) noexcept {
        if (bufL_.empty()) { outL = outR = 0.0f; return; }
        const std::size_t len = bufL_.size();
        const std::size_t rd  = (write_ + len - delay_) % len;

        const float dL = bufL_[rd];
        const float dR = bufR_[rd];
        outL = dL;
        outR = dR;

        // One-pole damping of the fed-back signal.
        lpL_ += kDamp_ * (dL - lpL_);
        lpR_ += kDamp_ * (dR - lpR_);

        // Ping-pong: the left tap feeds the right line and vice versa.
        bufL_[write_] = inL + lpR_ * kFeedback_;
        bufR_[write_] = inR + lpL_ * kFeedback_;
        write_ = (write_ + 1) % len;

        const float energy = (inL < 0.0f ? -inL : inL) + (inR < 0.0f ? -inR : inR);
        if (energy > 1.0e-6f) {
            // Enough frames for the feedback to decay below ~ -60 dB.
            tail_ = static_cast<std::int64_t>(delay_) * 8;
        } else if (tail_ > 0) {
            --tail_;
        }
    }

private:
    static constexpr float kFeedback_ = 0.42f;
    static constexpr float kDamp_     = 0.35f;

    double             sr_    = 48000.0;
    std::vector<float> bufL_{}, bufR_{};
    std::size_t        write_ = 0;
    std::size_t        delay_ = 0;
    float              lpL_   = 0.0f, lpR_ = 0.0f;
    std::int64_t       tail_  = 0;
};

} // namespace hem::dsp
