#pragma once

#include "ui/ParamBus.hpp"
#include "daw/Timeline.hpp"
#include "daw/Transport.hpp"
#include "midi/PatternForge.hpp"
#include "instruments/OneNoteForger.hpp"
#include "instruments/Sampler.hpp"
#include "dsp/PhysicalModels.hpp"
#include "ai/AceStepTags.hpp"

#include <string>

namespace hem::ui {

// Owns the live engine instances and keeps them in sync with the ParamBus.
// UI thread calls sync() each frame; audio thread calls the engines'
// own processors through the accessors here.
class EngineGlue {
public:
    explicit EngineGlue(double sampleRate);

    // Pull the current ParamBus state into every engine's parameters.
    // Safe to call every UI frame; no allocations.
    void sync(ParamBus& bus);

    // Accessors for the audio callback.
    hem::Transport&              transport()      noexcept { return transport_; }
    hem::midi::BeatPattern&      beatPattern()    noexcept { return beatPattern_; }
    hem::instruments::Sampler&   sampler()        noexcept { return sampler_; }
    hem::dsp::KarplusStrong&     karplus()        noexcept { return karplus_; }
    hem::dsp::BowedString&       bowed()          noexcept { return bowed_; }
    hem::dsp::Sub808&            sub808()         noexcept { return sub808_; }
    hem::ai::TagSet&             aceTags()        noexcept { return aceTags_; }
    hem::Timeline&               timeline()       noexcept { return timeline_; }
    const hem::Timeline&         timeline() const noexcept { return timeline_; }

    // Snapshot of per-tick parameters the audio thread wants to read.
    struct AudioParams {
        float masterGain       = 0.75f;
        float stereoWidth      = 1.0f;
        float trackFader       = 0.75f;
        bool  trackMute        = false;
        bool  trackPhaseInvert = false;
        float physTension      = 0.5f;
        float physBodyRes      = 0.5f;
        float physSubWeight    = 0.7f;
        float physHarmDrive    = 0.3f;
    };
    AudioParams audioSnapshot() const noexcept { return snap_; }

private:
    double                       sr_;
    hem::Transport               transport_;
    hem::midi::BeatPattern       beatPattern_;
    hem::instruments::Sampler    sampler_;
    hem::dsp::KarplusStrong      karplus_;
    hem::dsp::BowedString        bowed_;
    hem::dsp::Sub808             sub808_;
    hem::ai::TagSet              aceTags_;
    hem::Timeline                timeline_;
    AudioParams                  snap_{};
};

} // namespace hem::ui
