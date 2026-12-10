#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace hem::dsp {

// Schroeder/Freeverb-style stereo reverb used as the Send A return bus.
// Fed by the summed Send A signal from every channel; its wet output is
// mixed back into the master pre-limiter, scaled by the Reverb-return
// strip fader. The channel Send A knob sets how much of each channel is
// fed in.
//
// Four damped comb filters feed two all-pass diffusers per side; the two
// sides use slightly different delay lengths (a classic stereo spread).
// Room size and damping are fixed studio-return values.
//
// Threading: prepare() allocates (UI/ctor thread). process()/active()/
// reset() are audio-thread, allocation-free and lock-free. active() stays
// true while the tail is still audible after the input stops.
class Reverb {
public:
    void prepare(double sampleRate) {
        sr_ = (sampleRate > 0.0) ? sampleRate : 48000.0;
        const double scale = sr_ / 44100.0;   // tuning is quoted at 44.1 kHz

        static constexpr int combL[kCombs] = {1116, 1188, 1277, 1356};
        static constexpr int combR[kCombs] = {1116 + 23, 1188 + 23, 1277 + 23, 1356 + 23};
        static constexpr int apL[kAllpass] = {556, 441};
        static constexpr int apR[kAllpass] = {556 + 23, 441 + 23};

        for (int i = 0; i < kCombs; ++i) {
            comb_[0][i].init(static_cast<std::size_t>(combL[i] * scale));
            comb_[1][i].init(static_cast<std::size_t>(combR[i] * scale));
        }
        for (int i = 0; i < kAllpass; ++i) {
            allpass_[0][i].init(static_cast<std::size_t>(apL[i] * scale));
            allpass_[1][i].init(static_cast<std::size_t>(apR[i] * scale));
        }
        maxTail_ = static_cast<std::int64_t>(sr_ * 3.0);   // ~3 s decay
        tail_    = 0;
        reset();
    }

    void reset() noexcept {
        for (int c = 0; c < 2; ++c) {
            for (int i = 0; i < kCombs; ++i)   comb_[c][i].reset();
            for (int i = 0; i < kAllpass; ++i) allpass_[c][i].reset();
        }
        tail_ = 0;
    }

    bool active() const noexcept { return tail_ > 0; }

    void process(float inL, float inR, float& outL, float& outR) noexcept {
        const float in = (inL + inR) * 0.5f * kInGain_;
        outL = side(0, in);
        outR = side(1, in);

        const float energy = (inL < 0.0f ? -inL : inL) + (inR < 0.0f ? -inR : inR);
        if (energy > 1.0e-6f)      tail_ = maxTail_;
        else if (tail_ > 0)        --tail_;
    }

private:
    static constexpr int   kCombs     = 4;
    static constexpr int   kAllpass   = 2;
    static constexpr float kRoomSize_ = 0.84f;
    static constexpr float kDamp_     = 0.30f;
    static constexpr float kInGain_   = 0.30f;

    struct Comb {
        void init(std::size_t len) { buf_.assign(std::max<std::size_t>(len, 1), 0.0f); pos_ = 0; store_ = 0.0f; }
        void reset() noexcept { std::fill(buf_.begin(), buf_.end(), 0.0f); store_ = 0.0f; }
        float process(float x) noexcept {
            const float y = buf_[pos_];
            store_ = y * (1.0f - kDamp_) + store_ * kDamp_;
            buf_[pos_] = x + store_ * kRoomSize_;
            if (++pos_ >= buf_.size()) pos_ = 0;
            return y;
        }
        std::vector<float> buf_{};
        std::size_t        pos_   = 0;
        float              store_ = 0.0f;
    };

    struct Allpass {
        void init(std::size_t len) { buf_.assign(std::max<std::size_t>(len, 1), 0.0f); pos_ = 0; }
        void reset() noexcept { std::fill(buf_.begin(), buf_.end(), 0.0f); }
        float process(float x) noexcept {
            const float y = buf_[pos_];
            const float out = -x + y;
            buf_[pos_] = x + y * kFeed_;
            if (++pos_ >= buf_.size()) pos_ = 0;
            return out;
        }
        static constexpr float kFeed_ = 0.5f;
        std::vector<float> buf_{};
        std::size_t        pos_ = 0;
    };

    float side(int c, float in) noexcept {
        float acc = 0.0f;
        for (int i = 0; i < kCombs; ++i) acc += comb_[c][i].process(in);
        acc *= (1.0f / static_cast<float>(kCombs));
        for (int i = 0; i < kAllpass; ++i) acc = allpass_[c][i].process(acc);
        return acc;
    }

    double                               sr_      = 48000.0;
    std::int64_t                         maxTail_ = 0;
    std::int64_t                         tail_    = 0;
    std::array<std::array<Comb, kCombs>, 2>      comb_{};
    std::array<std::array<Allpass, kAllpass>, 2> allpass_{};
};

} // namespace hem::dsp
