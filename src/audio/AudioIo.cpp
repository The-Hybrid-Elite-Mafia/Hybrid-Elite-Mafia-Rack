#include "audio/AudioIo.hpp"
#include "daw/Timeline.hpp"
#include "midi/PatternForge.hpp"
#include "ui/ControlManifest.hpp"

#include <algorithm>
#include <cmath>

namespace hem::audio {

AudioIo::AudioIo(double sampleRate, std::size_t blockSize,
                 hem::ui::EngineGlue& glue, const hem::ui::ParamBus& bus,
                 Mode mode)
    : sr_(sampleRate), block_(std::max<std::size_t>(blockSize, 1)),
      glue_(glue), bus_(bus), mode_(mode),
      tlScratch_(block_ * 2, 0.0f),
      capture_(static_cast<int>(sampleRate)) {}

void AudioIo::processBlock(const float* inInterleaved, float* outInterleaved) noexcept {
    process(inInterleaved, outInterleaved, block_);
}

void AudioIo::process(const float* inInterleaved, float* outInterleaved,
                      std::size_t numFrames) noexcept {
    if (!outInterleaved) return;
    const auto inStride = static_cast<std::size_t>(std::max(inputChannels_, 0));
    std::size_t done = 0;
    while (done < numFrames) {
        const std::size_t n = std::min(block_, numFrames - done);
        const float* in = (inInterleaved && inStride > 0)
                        ? inInterleaved + done * inStride
                        : nullptr;
        renderChunk(in, outInterleaved + 2 * done, n);
        done += n;
    }
}

namespace {

constexpr double kFadeSeconds  = 0.005;   // click-free start/stop ramp
constexpr double kClickSeconds = 0.025;

std::int64_t stepSampleAt(std::int64_t step, double stepSamples) noexcept {
    return static_cast<std::int64_t>(std::ceil(static_cast<double>(step) * stepSamples));
}

} // namespace

void AudioIo::stopVoices() noexcept {
    glue_.sub808().stop();
    glue_.karplus().stop();
    glue_.bowed().stop();
    clickRemain_ = 0;
}

// Point the beat clock at the first 1/16 step at or after renderPos_.
void AudioIo::resyncBeatClock(double stepSamples) noexcept {
    stepSamples_ = stepSamples;
    std::int64_t k = static_cast<std::int64_t>(
        std::floor(static_cast<double>(renderPos_) / stepSamples));
    if (k < 0) k = 0;
    while (stepSampleAt(k, stepSamples) < renderPos_) ++k;
    nextStep_       = k;
    nextStepSample_ = stepSampleAt(k, stepSamples);
}

void AudioIo::renderChunk(const float* inInterleaved, float* outInterleaved,
                          std::size_t n) noexcept {
    hem::Transport& transport = glue_.transport();
    const hem::Transport::State state = transport.state();
    bool located = false;
    const std::int64_t playhead = transport.beginBlock(located);
    const bool rolling =
        state == hem::Transport::State::Playing ||
        state == hem::Transport::State::Recording;

    const float bpm = std::max(30.0f,
                               std::min(300.0f, bus_.get(hem::ui::ParamId::SessionBpm)));
    const double stepSamples = sr_ * 60.0 / static_cast<double>(bpm) / 4.0;  // 1/16

    if (rolling) {
        if (!wasRolling_ || located || playhead != renderPos_) {
            // Start, resume or locate: everything restarts from the
            // playhead. From the very top the audio starts at full level
            // (sample-exact); anywhere else it ramps in over a few ms.
            stopVoices();
            renderPos_ = playhead;
            fadeGain_  = (playhead == 0) ? 1.0f : 0.0f;
            resyncBeatClock(stepSamples);
        } else if (stepSamples != stepSamples_) {
            resyncBeatClock(stepSamples);
        }
    }
    fadeStep_ = static_cast<float>(1.0 / std::max(1.0, sr_ * kFadeSeconds));

    if (mode_ == Mode::Live) {
        const bool recording = (state == hem::Transport::State::Recording);
        capture_.setArmed(recording &&
                          bus_.get(hem::ui::ParamId::Track_RecordArm) >= 0.5f);
        if (inInterleaved)
            capture_.pushInput(inInterleaved, n, inputChannels_, renderPos_);
    }

    // Stopped or paused and the fade-out has finished: silence, no DSP.
    if (!rolling && fadeGain_ <= 0.0f) {
        if (wasRolling_) stopVoices();
        wasRolling_ = false;
        std::fill(outInterleaved, outInterleaved + 2 * n, 0.0f);
        written_ += n;
        return;
    }

    const auto snap = glue_.audioSnapshot();

    // One pinned beat pattern and one pinned timeline per chunk: both are
    // immutable for as long as the pins live, whatever the UI thread does.
    const auto  beatPin = glue_.beatSnapshot();
    const auto& bp      = *beatPin;
    const bool metronomeOn =
        mode_ == Mode::Live &&
        bus_.get(hem::ui::ParamId::TransportMetronome) >= 0.5f;

    float* const tlBuf = tlScratch_.data();
    {
        const auto tlPin = glue_.timeline().acquireSnapshot();
        hem::Timeline::renderBlockFrom(*tlPin, renderPos_,
                                       static_cast<int>(n), tlBuf);
    }

    const auto& r808    = bp.row(hem::midi::DrumLane::Deep808Sub);
    const auto& rBanjo  = bp.row(hem::midi::DrumLane::BanjoRoll);
    const auto& rFiddle = bp.row(hem::midi::DrumLane::FiddleChop);
    const int clickLen = std::max(1, static_cast<int>(sr_ * kClickSeconds));

    for (std::size_t i = 0; i < n; ++i) {
        if (rolling) {
            fadeGain_ = std::min(1.0f, fadeGain_ + fadeStep_);

            const std::int64_t now = renderPos_ + static_cast<std::int64_t>(i);
            while (now >= nextStepSample_) {
                const auto step = static_cast<std::size_t>(nextStep_ % 32);
                // Metronome: click every quarter note, accent on the bar.
                if (metronomeOn && (nextStep_ % 4) == 0) {
                    clickFreq_   = (nextStep_ % 16) == 0 ? 2000.0f : 1000.0f;
                    clickPhase_  = 0.0f;
                    clickRemain_ = clickLen;
                }
                if (r808.steps[step].on) {
                    glue_.sub808().trigger(55.0f, snap.physSubWeight,
                                           snap.physHarmDrive, 0.5f);
                }
                if (rBanjo.steps[step].on) {
                    glue_.karplus().pluck(220.0f, snap.physHarmDrive, 0.5f,
                                          std::max(0.25f, snap.physTension));
                }
                if (rFiddle.steps[step].on) {
                    glue_.bowed().bow(330.0f, snap.physTension, 0.5f);
                }
                ++nextStep_;
                nextStepSample_ = stepSampleAt(nextStep_, stepSamples_);
            }
        } else {
            fadeGain_ = std::max(0.0f, fadeGain_ - fadeStep_);
        }

        float mono = 0.0f;
        mono += glue_.sub808().process();
        mono += glue_.karplus().process();
        mono += glue_.bowed().process();
        mono *= 0.33f;

        // Metronome click.
        float click = 0.0f;
        if (clickRemain_ > 0) {
            const float env = static_cast<float>(clickRemain_)
                            / static_cast<float>(clickLen);
            click = 0.35f * env * std::sin(clickPhase_);
            clickPhase_ += 2.0f * 3.14159265f * clickFreq_
                        / static_cast<float>(sr_);
            if (clickPhase_ > 6.2831853f) clickPhase_ -= 6.2831853f;
            --clickRemain_;
        }

        if (snap.trackMute)        mono = 0.0f;
        if (snap.trackPhaseInvert) mono = -mono;

        float l = mono * snap.trackFader * snap.masterGain
                + tlBuf[2 * i    ] * snap.masterGain
                + click * snap.masterGain;
        float r = mono * snap.trackFader * snap.masterGain
                + tlBuf[2 * i + 1] * snap.masterGain
                + click * snap.masterGain;

        const float mid  = 0.5f * (l + r);
        const float side = 0.5f * (l - r) * snap.stereoWidth;
        l = (mid + side) * fadeGain_;
        r = (mid - side) * fadeGain_;

        l = std::clamp(l, -1.0f, 1.0f);
        r = std::clamp(r, -1.0f, 1.0f);

        outInterleaved[2 * i    ] = l;
        outInterleaved[2 * i + 1] = r;
    }

    renderPos_ += static_cast<std::int64_t>(n);
    if (rolling) {
        transport.advancePlayhead(static_cast<std::int64_t>(n));
    } else if (fadeGain_ <= 0.0f) {
        stopVoices();
    }
    wasRolling_ = rolling;
    written_ += n;
}

} // namespace hem::audio
