#pragma once

#include "core/SnapshotCell.hpp"
#include "ui/ParamBus.hpp"
#include "daw/Timeline.hpp"
#include "daw/Transport.hpp"
#include "midi/PatternForge.hpp"
#include "instruments/OneNoteForger.hpp"
#include "instruments/Sampler.hpp"
#include "dsp/PhysicalModels.hpp"
#include "ai/AceStepTags.hpp"

#include <atomic>
#include <string>

namespace hem::ui {

// Owns the engine instances and keeps them in sync with the ParamBus.
//
// Threading contract:
//  - The UI thread calls sync() each frame and makes every edit (timeline,
//    beat pattern, tags).
//  - The audio thread reads only through audioSnapshot(), beatSnapshot(),
//    timeline().renderBlock()/acquireSnapshot() and transport(); none of
//    those lock or allocate. It alone drives the synth voices returned by
//    karplus()/bowed()/sub808()/sampler().
//  - An offline render never borrows a live EngineGlue's voices: it
//    builds its own EngineGlue and calls copyProjectStateFrom().
class EngineGlue {
public:
    using BeatPin = SnapshotCell<hem::midi::BeatPattern>::Pin;

    explicit EngineGlue(double sampleRate);
    EngineGlue(const EngineGlue&)            = delete;
    EngineGlue& operator=(const EngineGlue&) = delete;

    double sampleRate() const noexcept { return sr_; }

    // UI thread, once per frame: consume transport and ACE triggers and
    // pull every continuous parameter.
    void sync(ParamBus& bus);

    // Pull continuous parameters only; consumes no trigger.
    void pullParams(const ParamBus& bus) noexcept;

    // Copy the project content (timeline tracks, beat pattern, mixer and
    // synth parameters) from `other`. Voices and transport stay untouched,
    // so a fresh EngineGlue renders the same project from silence at 0.
    // Must run on the thread that edits `other`.
    void copyProjectStateFrom(const EngineGlue& other);

    hem::Transport&              transport()       noexcept { return transport_; }
    const hem::Transport&        transport() const noexcept { return transport_; }
    hem::instruments::Sampler&   sampler()         noexcept { return sampler_; }
    hem::dsp::KarplusStrong&     karplus()         noexcept { return karplus_; }
    hem::dsp::BowedString&       bowed()           noexcept { return bowed_; }
    hem::dsp::Sub808&            sub808()          noexcept { return sub808_; }
    hem::ai::TagSet&             aceTags()         noexcept { return aceTags_; }
    hem::Timeline&               timeline()        noexcept { return timeline_; }
    const hem::Timeline&         timeline()  const noexcept { return timeline_; }

    // Beat pattern. Read it on the UI thread through beatPattern(); change
    // it only through editBeatPattern() or setBeatPattern(), which publish
    // the result for the audio thread.
    const hem::midi::BeatPattern& beatPattern() const noexcept { return beatPattern_; }

    class BeatEdit {
    public:
        explicit BeatEdit(EngineGlue& g) noexcept : g_(g) {}
        BeatEdit(const BeatEdit&)            = delete;
        BeatEdit& operator=(const BeatEdit&) = delete;
        ~BeatEdit() { g_.publishBeatPattern(); }
        hem::midi::BeatPattern& operator*()  noexcept { return g_.beatPattern_; }
        hem::midi::BeatPattern* operator->() noexcept { return &g_.beatPattern_; }
    private:
        EngineGlue& g_;
    };
    BeatEdit editBeatPattern() noexcept { return BeatEdit(*this); }
    void     setBeatPattern(const hem::midi::BeatPattern& p);

    // Audio thread: pin the published beat pattern for one block.
    BeatPin beatSnapshot() const noexcept { return beatCell_.pin(); }

    // Per-block parameters for the audio thread.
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
    AudioParams audioSnapshot() const noexcept;

private:
    void publishBeatPattern();

    double                       sr_;
    hem::Transport               transport_;
    hem::midi::BeatPattern       beatPattern_;
    SnapshotCell<hem::midi::BeatPattern> beatCell_;
    hem::instruments::Sampler    sampler_;
    hem::dsp::KarplusStrong      karplus_;
    hem::dsp::BowedString        bowed_;
    hem::dsp::Sub808             sub808_;
    hem::ai::TagSet              aceTags_;
    hem::Timeline                timeline_;

    std::atomic<float> masterGain_{0.75f};
    std::atomic<float> stereoWidth_{1.0f};
    std::atomic<float> trackFader_{0.75f};
    std::atomic<bool>  trackMute_{false};
    std::atomic<bool>  trackPhaseInvert_{false};
    std::atomic<float> physTension_{0.5f};
    std::atomic<float> physBodyRes_{0.5f};
    std::atomic<float> physSubWeight_{0.7f};
    std::atomic<float> physHarmDrive_{0.3f};
};

} // namespace hem::ui
