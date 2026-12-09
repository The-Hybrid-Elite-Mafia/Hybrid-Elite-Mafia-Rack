#include "audio/AudioIo.hpp"
#include "daw/Timeline.hpp"
#include "midi/PatternForge.hpp"
#include "ui/ControlManifest.hpp"

#include <algorithm>
#include <cmath>
#include <vector>

namespace hem::audio {

AudioIo::AudioIo(double sampleRate, std::size_t blockSize,
                 hem::ui::EngineGlue& glue, hem::ui::ParamBus& bus)
    : sr_(sampleRate), block_(blockSize),
      glue_(glue), bus_(bus),
      capture_(static_cast<int>(sampleRate)) {}

void AudioIo::processBlock(const float* inInterleaved, float* outInterleaved) {
    if (!outInterleaved) return;

    // Live input capture: forward every incoming frame to the capture
    // buffer, which itself only appends when it has been armed. Armed
    // state is driven by Track_RecordArm in sync() + EngineGlue below.
    const bool recording =
        glue_.transport().state() == hem::Transport::State::Recording;
    capture_.setArmed(recording && bus_.get(hem::ui::ParamId::Track_RecordArm) >= 0.5f);
    if (inInterleaved) {
        capture_.pushInput(inInterleaved, block_, inputChannels_);
    }

    const auto snap = glue_.audioSnapshot();
    const float bpm = std::max(30.0f,
                               std::min(300.0f, bus_.get(hem::ui::ParamId::SessionBpm)));
    const double stepSec = 60.0 / static_cast<double>(bpm) / 4.0;  // 1/16

    auto& bp = glue_.beatPattern();
    const bool transportPlaying =
        glue_.transport().state() == hem::Transport::State::Playing ||
        glue_.transport().state() == hem::Transport::State::Recording;
    const bool metronomeOn =
        bus_.get(hem::ui::ParamId::TransportMetronome) >= 0.5f;

    // Pre-render this block of the multi-track timeline (always-on; muted
    // tracks and empty tracks cost ~0). Uses the audio thread's monotonic
    // frame counter as the absolute timeline position.
    std::vector<float> tlBuf(block_ * 2, 0.0f);
    if (transportPlaying) {
        glue_.timeline().renderBlock(
            static_cast<std::int64_t>(written_),
            static_cast<int>(block_),
            tlBuf.data());
    }

    for (std::size_t i = 0; i < block_; ++i) {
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

    glue_.transport().advance(static_cast<int>(block_));
    written_ += block_;
}

} // namespace hem::audio
