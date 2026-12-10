#include "dsp/Limiter.hpp"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace hem::dsp {

namespace {

// Within 0.005 dB of unity the release lands on exactly 1.
constexpr double kSnapToUnity = 0.99943;

// Interpolator taps: phase p estimates the signal at (n - G + p/4), from
// inputs x[n-k], k = 0..T-1. Phase 0 is exactly x[n - G].
void makeTaps(std::array<std::array<float, TruePeakLimiter::kTapsPerPhase>,
                         TruePeakLimiter::kOversample>& taps) {
    constexpr int T = TruePeakLimiter::kTapsPerPhase;
    constexpr int G = TruePeakLimiter::kGroupDelay;
    constexpr double halfSpan = T / 2.0 + 0.5;
    for (int p = 0; p < TruePeakLimiter::kOversample; ++p) {
        double sum = 0.0;
        for (int k = 0; k < T; ++k) {
            const double d = static_cast<double>(G - k) - static_cast<double>(p) / 4.0;
            const double sinc = (d == 0.0) ? 1.0
                              : std::sin(std::numbers::pi * d) / (std::numbers::pi * d);
            const double w = 0.5 * (1.0 + std::cos(std::numbers::pi * d / halfSpan));
            taps[static_cast<std::size_t>(p)][static_cast<std::size_t>(k)] =
                static_cast<float>(sinc * w);
            sum += sinc * w;
        }
        // Unity gain at DC for every phase.
        if (p != 0)
            for (auto& t : taps[static_cast<std::size_t>(p)])
                t = static_cast<float>(static_cast<double>(t) / sum);
    }
}

} // namespace

void TruePeakLimiter::prepare(double sampleRate, float ceilingDb,
                              float lookaheadMs, float releaseMs) {
    sr_      = sampleRate > 0.0 ? sampleRate : 48000.0;
    ceiling_ = std::pow(10.0f, std::min(ceilingDb, 0.0f) / 20.0f);
    window_  = std::max(2, static_cast<int>(std::lround(
                   static_cast<double>(lookaheadMs) * 0.001 * sr_)));
    delay_   = (window_ - 1) + kGroupDelay;
    release_ = 1.0 - std::exp(-1.0 / (static_cast<double>(std::max(1.0f, releaseMs)) * 0.001 * sr_));
    makeTaps(taps_);

    minCap_ = window_ + 1;
    minVal_.assign(static_cast<std::size_t>(minCap_), 1.0);
    minIdx_.assign(static_cast<std::size_t>(minCap_), 0);
    avgRing_.assign(static_cast<std::size_t>(window_), 1.0);
    delayL_.assign(static_cast<std::size_t>(delay_ + 1), 0.0f);
    delayR_.assign(static_cast<std::size_t>(delay_ + 1), 0.0f);
    reset();
}

void TruePeakLimiter::reset() noexcept {
    for (auto& h : hist_) h.fill(0.0f);
    histPos_ = 0;
    env_     = 1.0;
    minHead_ = minTail_ = 0;
    std::fill(avgRing_.begin(), avgRing_.end(), 1.0);
    avgSum_  = static_cast<double>(window_);
    avgPos_  = 0;
    std::fill(delayL_.begin(), delayL_.end(), 0.0f);
    std::fill(delayR_.begin(), delayR_.end(), 0.0f);
    delayPos_ = 0;
    index_    = 0;
    gain_     = 1.0;
    minGain_  = 1.0f;
}

float TruePeakLimiter::takeMinGain() noexcept {
    const float g = minGain_;
    minGain_ = static_cast<float>(gain_);
    return g;
}

float TruePeakLimiter::detectPeak(float l, float r) noexcept {
    histPos_ = (histPos_ + 1) % kTapsPerPhase;
    hist_[0][static_cast<std::size_t>(histPos_)] = l;
    hist_[1][static_cast<std::size_t>(histPos_)] = r;
    float peak = 0.0f;
    for (std::size_t ch = 0; ch < 2; ++ch) {
        const auto& h = hist_[ch];
        for (std::size_t p = 0; p < static_cast<std::size_t>(kOversample); ++p) {
            float acc = 0.0f;
            int idx = histPos_;
            for (std::size_t k = 0; k < static_cast<std::size_t>(kTapsPerPhase); ++k) {
                acc += taps_[p][k] * h[static_cast<std::size_t>(idx)];
                idx = (idx == 0) ? kTapsPerPhase - 1 : idx - 1;
            }
            peak = std::max(peak, std::fabs(acc));
        }
    }
    return peak;
}

void TruePeakLimiter::processFrame(float& left, float& right) noexcept {
    // 1. Gain this moment's peak needs (peak of input frame n - G).
    const float  peak = detectPeak(left, right);
    const double need = (peak > ceiling_) ? static_cast<double>(ceiling_) / static_cast<double>(peak)
                                          : 1.0;

    // 2. Release envelope: drops at once, recovers exponentially. Never
    //    above `need`.
    env_ = env_ + (1.0 - env_) * release_;
    if (env_ > kSnapToUnity) env_ = 1.0;
    env_ = std::min(need, env_);

    // 3. Minimum over the last L envelope values (monotonic deque).
    while (minTail_ != minHead_) {
        const int last = (minTail_ == 0) ? minCap_ - 1 : minTail_ - 1;
        if (minVal_[static_cast<std::size_t>(last)] < env_) break;
        minTail_ = last;
    }
    minVal_[static_cast<std::size_t>(minTail_)] = env_;
    minIdx_[static_cast<std::size_t>(minTail_)] = index_;
    minTail_ = (minTail_ + 1) % minCap_;
    while (minIdx_[static_cast<std::size_t>(minHead_)] <= index_ - window_)
        minHead_ = (minHead_ + 1) % minCap_;
    const double held = minVal_[static_cast<std::size_t>(minHead_)];

    // 4. Average of the last L held minima: a ramp that reaches the
    //    needed gain exactly when the peak comes out of the delay.
    avgSum_ += held - avgRing_[static_cast<std::size_t>(avgPos_)];
    avgRing_[static_cast<std::size_t>(avgPos_)] = held;
    avgPos_ = (avgPos_ + 1) % window_;
    // Never more than the held minimum's ceiling: guards rounding in the sum.
    gain_ = std::min(1.0, avgSum_ / static_cast<double>(window_));
    ++index_;

    // 5. Delay the audio by L - 1 + G and apply the gain.
    const auto w = static_cast<std::size_t>(delayPos_);
    delayL_[w] = left;
    delayR_[w] = right;
    delayPos_ = (delayPos_ + 1) % (delay_ + 1);
    const auto rd = static_cast<std::size_t>(delayPos_);   // oldest frame
    if (gain_ >= 1.0) {
        left  = delayL_[rd];
        right = delayR_[rd];
    } else {
        const float g = static_cast<float>(gain_);
        left  = delayL_[rd] * g;
        right = delayR_[rd] * g;
        // Rounding of the float multiply may land a hair above the
        // ceiling; never let it.
        left  = std::clamp(left,  -ceiling_, ceiling_);
        right = std::clamp(right, -ceiling_, ceiling_);
    }
    minGain_ = std::min(minGain_, static_cast<float>(gain_));
}

void TruePeakLimiter::process(float* left, float* right, std::size_t n) noexcept {
    for (std::size_t i = 0; i < n; ++i) processFrame(left[i], right[i]);
}

} // namespace hem::dsp
