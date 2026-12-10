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

void AudioIo::renderChunk(const float* inInterleaved, float* outInterleaved,
                          std::size_t n) noexcept {
    const hem::Transport::State state = glue_.transport().state();

    if (mode_ == Mode::Live) {
        const bool recording = (state == hem::Transport::State::Recording);
        capture_.setArmed(recording &&
                          bus_.get(hem::ui::ParamId::Track_RecordArm) >= 0.5f);
        if (inInterleaved)
            capture_.pushInput(inInterleaved, n, inputChannels_);
    }

    const auto snap = glue_.audioSnapshot();
    const float bpm = std::max(30.0f,
                               std::min(300.0f, bus_.get(hem::ui::ParamId::SessionBpm)));
    const double stepSec = 60.0 / static_cast<double>(bpm) / 4.0;  // 1/16

    // One pinned beat pattern and one pinned timeline per chunk: both are
    // immutable for as long as the pins live, whatever the UI thread does.
    const auto  beatPin = glue_.beatSnapshot();
    const auto& bp      = *beatPin;
    const bool transportPlaying =
        state == hem::Transport::State::Playing ||
        state == hem::Transport::State::Recording;
    const bool metronomeOn =
        mode_ == Mode::Live &&
        bus_.get(hem::ui::ParamId::TransportMetronome) >= 0.5f;

    float* const tlBuf = tlScratch_.data();
    if (transportPlaying) {
        const auto tlPin = glue_.timeline().acquireSnapshot();
        hem::Timeline::renderBlockFrom(*tlPin,
                                       static_cast<std::int64_t>(written_),
                                       static_cast<int>(n), tlBuf);
    }

    for (std::size_t i = 0; i < n; ++i) {
        if (!transportPlaying) { outInterleaved[2*i] = 0.0f; outInterleaved[2*i+1] = 0.0f; continue; }
        // Advance the beat step accumulator.
        beatAccumSec_ += 1.0 / sr_;
        if (beatAccumSec_ >= stepSec) {
            beatAccumSec_ -= stepSec;
            beatStep_ = (beatStep_ + 1) % 32;
            // Metronome: click every quarter (step % 4 == 0), accent on bar.
            if (metronomeOn && (beatStep_ % 4) == 0) {
                const bool accent = (beatStep_ == 0);
                clickFreq_   = accent ? 2000.0f : 1000.0f;
                clickPhase_  = 0.0f;
                clickRemain_ = static_cast<int>(sr_ * 0.025);  // 25 ms
            }

            const auto& r808    = bp.row(hem::midi::DrumLane::Deep808Sub);
            const auto& rBanjo  = bp.row(hem::midi::DrumLane::BanjoRoll);
            const auto& rFiddle = bp.row(hem::midi::DrumLane::FiddleChop);
            if (r808.steps[static_cast<std::size_t>(beatStep_)].on) {
                glue_.sub808().trigger(55.0f, snap.physSubWeight,
                                       snap.physHarmDrive, 0.5f);
            }
            if (rBanjo.steps[static_cast<std::size_t>(beatStep_)].on) {
                glue_.karplus().pluck(220.0f, snap.physHarmDrive, 0.5f,
                                      std::max(0.25f, snap.physTension));
            }
            if (rFiddle.steps[static_cast<std::size_t>(beatStep_)].on) {
                glue_.bowed().bow(330.0f, snap.physTension, 0.5f);
            }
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
                            / (static_cast<float>(sr_) * 0.025f);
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
        l = mid + side;
        r = mid - side;

        l = std::clamp(l, -1.0f, 1.0f);
        r = std::clamp(r, -1.0f, 1.0f);

        outInterleaved[2 * i    ] = l;
        outInterleaved[2 * i + 1] = r;
    }

    glue_.transport().advance(static_cast<int>(n));
    written_ += n;
}

} // namespace hem::audio
