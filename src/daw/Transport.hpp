#pragma once

#include <atomic>
#include <cstdint>

namespace hem {

// DAW master transport. BPM, time signature, sample rate, current frame
// position. Thread-safe getters for the UI; the audio thread drives the
// position via advance(). PPQ <-> samples conversion is exact in double.
class Transport {
public:
    enum class State : int { Stopped = 0, Playing = 1, Paused = 2, Recording = 3 };

    Transport() = default;

    void setSampleRate(double sr) noexcept { sampleRate_ = (sr > 0.0 ? sr : 48000.0); }
    double sampleRate() const noexcept     { return sampleRate_; }

    void setBpm(double bpm) noexcept { bpm_ = (bpm > 0.0 ? bpm : 120.0); }
    double bpm() const noexcept      { return bpm_; }

    void setTimeSignature(int numerator, int denominator) noexcept {
        if (numerator   > 0) tsNumerator_   = numerator;
        if (denominator > 0) tsDenominator_ = denominator;
    }
    int tsNumerator()   const noexcept { return tsNumerator_;   }
    int tsDenominator() const noexcept { return tsDenominator_; }

    void setState(State s) noexcept  { state_.store(s, std::memory_order_release); }
    State state() const noexcept     { return state_.load(std::memory_order_acquire); }

    void setPositionSamples(std::int64_t s) noexcept { positionSamples_.store(s, std::memory_order_release); }
    std::int64_t positionSamples() const noexcept    { return positionSamples_.load(std::memory_order_acquire); }

    // Advance the position by N frames; called once per audio block.
    void advance(int frames) noexcept {
        if (state() == State::Playing || state() == State::Recording) {
            positionSamples_.fetch_add(static_cast<std::int64_t>(frames), std::memory_order_acq_rel);
        }
    }

    // Beats (quarter notes) <-> samples at the current BPM and sample rate.
    double beatsToSeconds(double beats) const noexcept { return (beats * 60.0) / bpm_; }
    double secondsToBeats(double sec)   const noexcept { return (sec * bpm_) / 60.0; }

    double beatsToSamples(double beats) const noexcept { return beatsToSeconds(beats) * sampleRate_; }
    double samplesToBeats(double s)     const noexcept { return secondsToBeats(s / sampleRate_); }

    double positionBeats() const noexcept {
        return samplesToBeats(static_cast<double>(positionSamples()));
    }

private:
    double             sampleRate_      = 48000.0;
    double             bpm_             = 120.0;
    int                tsNumerator_     = 4;
    int                tsDenominator_   = 4;
    std::atomic<State> state_{State::Stopped};
    std::atomic<std::int64_t> positionSamples_{0};
};

} // namespace hem
