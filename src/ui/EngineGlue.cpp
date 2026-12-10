#include "ui/EngineGlue.hpp"

#include <memory>

namespace hem::ui {

EngineGlue::EngineGlue(double sampleRate)
    : sr_(sampleRate),
      timeline_(static_cast<int>(sampleRate)) {
    transport_.setSampleRate(sampleRate);
    sampler_.setSampleRate(sampleRate);
    karplus_.setSampleRate(sampleRate);
    bowed_.setSampleRate(sampleRate);
    sub808_.setSampleRate(sampleRate);
    setBeatPattern(hem::midi::generateCountryTrapPattern());
}

void EngineGlue::publishBeatPattern() {
    beatCell_.publish(std::make_unique<const hem::midi::BeatPattern>(beatPattern_));
}

void EngineGlue::setBeatPattern(const hem::midi::BeatPattern& p) {
    beatPattern_ = p;
    publishBeatPattern();
}

EngineGlue::AudioParams EngineGlue::audioSnapshot() const noexcept {
    AudioParams p;
    p.masterGain       = masterGain_.load(std::memory_order_relaxed);
    p.stereoWidth      = stereoWidth_.load(std::memory_order_relaxed);
    p.trackFader       = trackFader_.load(std::memory_order_relaxed);
    p.trackMute        = trackMute_.load(std::memory_order_relaxed);
    p.trackPhaseInvert = trackPhaseInvert_.load(std::memory_order_relaxed);
    p.physTension      = physTension_.load(std::memory_order_relaxed);
    p.physBodyRes      = physBodyRes_.load(std::memory_order_relaxed);
    p.physSubWeight    = physSubWeight_.load(std::memory_order_relaxed);
    p.physHarmDrive    = physHarmDrive_.load(std::memory_order_relaxed);
    return p;
}

void EngineGlue::pullParams(const ParamBus& bus) noexcept {
    masterGain_.store(bus.get(ParamId::Track_MasterFader), std::memory_order_relaxed);
    stereoWidth_.store(bus.get(ParamId::Master_StereoWidth), std::memory_order_relaxed);
    trackFader_.store(bus.get(ParamId::Mixer_ChannelFader), std::memory_order_relaxed);
    trackMute_.store(bus.get(ParamId::Track_Mute) >= 0.5f, std::memory_order_relaxed);
    trackPhaseInvert_.store(bus.get(ParamId::Track_PhaseInvert) >= 0.5f,
                            std::memory_order_relaxed);

    physTension_.store(bus.get(ParamId::Phys_StringTension), std::memory_order_relaxed);
    physBodyRes_.store(bus.get(ParamId::Phys_BodyResonance), std::memory_order_relaxed);
    physSubWeight_.store(bus.get(ParamId::Phys_SubWeight), std::memory_order_relaxed);
    physHarmDrive_.store(bus.get(ParamId::Phys_HarmonicDrive), std::memory_order_relaxed);
}

void EngineGlue::copyProjectStateFrom(const EngineGlue& other) {
    timeline_.assignTracksFrom(other.timeline_);
    setBeatPattern(other.beatPattern_);

    const AudioParams p = other.audioSnapshot();
    masterGain_.store(p.masterGain, std::memory_order_relaxed);
    stereoWidth_.store(p.stereoWidth, std::memory_order_relaxed);
    trackFader_.store(p.trackFader, std::memory_order_relaxed);
    trackMute_.store(p.trackMute, std::memory_order_relaxed);
    trackPhaseInvert_.store(p.trackPhaseInvert, std::memory_order_relaxed);
    physTension_.store(p.physTension, std::memory_order_relaxed);
    physBodyRes_.store(p.physBodyRes, std::memory_order_relaxed);
    physSubWeight_.store(p.physSubWeight, std::memory_order_relaxed);
    physHarmDrive_.store(p.physHarmDrive, std::memory_order_relaxed);
}

void EngineGlue::sync(ParamBus& bus) {
    transport_.setBpm(bus.get(ParamId::SessionBpm));
    if (bus.consume(ParamId::TransportPlay))
        transport_.setState(hem::Transport::State::Playing);
    if (bus.consume(ParamId::TransportStop)) {
        // STOP rewinds to the top; PAUSE holds the playhead where it is.
        transport_.setState(hem::Transport::State::Stopped);
        transport_.setPositionSamples(0);
    }
    if (bus.consume(ParamId::TransportPause))
        transport_.setState(hem::Transport::State::Paused);
    if (bus.consume(ParamId::TransportRecord))
        transport_.setState(hem::Transport::State::Recording);

    pullParams(bus);

    // ACE-Step tags: translate on/off chips into the TagSet.
    aceTags_.clear();
    struct T { ParamId p; const char* tag; };
    const T tags[] = {
        {ParamId::Ace_TagCountryTrap,     "country trap crossover"},
        {ParamId::Ace_TagDeeringBanjo,    "Deering electric banjo"},
        {ParamId::Ace_TagSlideGuitar,     "acoustic slide guitar"},
        {ParamId::Ace_TagFiddle,          "fiddle"},
        {ParamId::Ace_TagSub808,          "deep 808 sub bass"},
        {ParamId::Ace_TagTrapHats,        "crisp trap hi-hats"},
        {ParamId::Ace_TagNoSnare,         "no snare"},
        {ParamId::Ace_TagNoPiano,         "no piano"},
        {ParamId::Ace_TagMaleLeadVocal,   "clean dry close-mic male lead vocal"},
        {ParamId::Ace_TagNoBackingVocals, "no backing vocals"},
    };
    for (const auto& t : tags) {
        if (bus.get(t.p) >= 0.5f) aceTags_.addTag(t.tag);
    }
    if (bus.consume(ParamId::Ace_PresetCountryTrap))     aceTags_.loadPresetCountryTrap();
    if (bus.consume(ParamId::Ace_PresetInstrumentalOnly)) aceTags_.loadPresetInstrumentalOnly();
    if (bus.consume(ParamId::Ace_ClearTags))              aceTags_.clear();
}

} // namespace hem::ui
