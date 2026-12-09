#include "ui/EngineGlue.hpp"

namespace hem::ui {

EngineGlue::EngineGlue(double sampleRate)
    : sr_(sampleRate),
      timeline_(static_cast<int>(sampleRate)) {
    transport_.setSampleRate(sampleRate);
    sampler_.setSampleRate(sampleRate);
    karplus_.setSampleRate(sampleRate);
    bowed_.setSampleRate(sampleRate);
    sub808_.setSampleRate(sampleRate);
    beatPattern_ = hem::midi::generateCountryTrapPattern();
}

void EngineGlue::sync(ParamBus& bus) {
    transport_.setBpm(bus.get(ParamId::SessionBpm));
    if (bus.consume(ParamId::TransportPlay))
        transport_.setState(hem::Transport::State::Playing);
    if (bus.consume(ParamId::TransportStop))
        transport_.setState(hem::Transport::State::Stopped);
    if (bus.consume(ParamId::TransportPause))
        transport_.setState(hem::Transport::State::Paused);
    if (bus.consume(ParamId::TransportRecord))
        transport_.setState(hem::Transport::State::Recording);

    // Mixer snapshot read by audio thread.
    snap_.masterGain       = bus.get(ParamId::Track_MasterFader);
    snap_.stereoWidth      = bus.get(ParamId::Master_StereoWidth);
    snap_.trackFader       = bus.get(ParamId::Mixer_ChannelFader);
    snap_.trackMute        = bus.get(ParamId::Track_Mute)        >= 0.5f;
    snap_.trackPhaseInvert = bus.get(ParamId::Track_PhaseInvert) >= 0.5f;

    // Physical modeling params -- stored in the snapshot so trigger()
    // calls on the audio thread can read them.
    snap_.physTension   = bus.get(ParamId::Phys_StringTension);
    snap_.physBodyRes   = bus.get(ParamId::Phys_BodyResonance);
    snap_.physSubWeight = bus.get(ParamId::Phys_SubWeight);
    snap_.physHarmDrive = bus.get(ParamId::Phys_HarmonicDrive);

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
