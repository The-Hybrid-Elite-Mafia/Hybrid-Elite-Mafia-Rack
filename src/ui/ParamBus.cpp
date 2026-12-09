#include "ui/ParamBus.hpp"

namespace hem::ui {

ParamBus::ParamBus() noexcept {
    resetToDefaults();
}

std::size_t ParamBus::index(ParamId p) noexcept {
    const auto i = static_cast<std::size_t>(static_cast<int>(p));
    return (i < kNumSlots) ? i : (kNumSlots - 1);
}

void ParamBus::set(ParamId p, float value) noexcept {
    values_[index(p)].store(value, std::memory_order_release);
}

float ParamBus::get(ParamId p) const noexcept {
    return values_[index(p)].load(std::memory_order_acquire);
}

void ParamBus::fire(ParamId p) noexcept {
    values_[index(p)].store(1.0f, std::memory_order_release);
}

bool ParamBus::consume(ParamId p) noexcept {
    const float expected = 1.0f;
    const float current  = values_[index(p)].load(std::memory_order_acquire);
    if (current < 0.5f) return false;
    // best-effort reset -- a racing UI fire() may re-arm us; that's fine.
    values_[index(p)].store(0.0f, std::memory_order_release);
    (void)expected;
    return true;
}

void ParamBus::resetToDefaults() noexcept {
    for (std::size_t i = 0; i < kNumSlots; ++i) {
        values_[i].store(0.0f, std::memory_order_relaxed);
    }
    // Sensible starting values for the knobs that most want a non-zero home.
    set(ParamId::SessionBpm,                    120.0f);
    set(ParamId::OneNote_Attack,                0.02f);
    set(ParamId::OneNote_Decay,                 0.10f);
    set(ParamId::OneNote_Sustain,               0.80f);
    set(ParamId::OneNote_Release,               0.25f);
    set(ParamId::OneNote_FormantShift,          0.0f);
    set(ParamId::OneNote_VelocityTrack,         0.5f);
    set(ParamId::OneNote_RoundRobin,            0.0f);
    set(ParamId::OneNote_MonoPoly,              1.0f);
    set(ParamId::Phys_StringTension,            0.5f);
    set(ParamId::Phys_PickPosition,             0.25f);
    set(ParamId::Phys_BodyResonance,            0.5f);
    set(ParamId::Phys_SubWeight,                0.7f);
    set(ParamId::Phys_HarmonicDrive,            0.3f);
    set(ParamId::Phys_GlideTime,                0.05f);
    set(ParamId::Phys_ModePlucked,              1.0f);
    set(ParamId::Beat_Swing,                    0.5f);
    set(ParamId::Beat_VelocityAccent,           0.6f);
    set(ParamId::Beat_Probability,              1.0f);
    set(ParamId::Beat_StepResolution,           16.0f);
    set(ParamId::Beat_PatternLength,            32.0f);
    set(ParamId::Mixer_ChannelFader,            0.75f);
    set(ParamId::Master_StereoWidth,            1.0f);
    set(ParamId::Master_MonitorLevel,           0.75f);
    set(ParamId::Track_MasterFader,             0.75f);
    set(ParamId::Ace_InferenceSteps,            30.0f);
    set(ParamId::Ace_GuidanceScale,             4.0f);
    set(ParamId::Ace_AudioCoverStrength,        0.5f);
    set(ParamId::Ace_Duration,                  180.0f);
    set(ParamId::Ace_AudioInfluence,            0.5f);
    for (int i = 0; i < 13; ++i) {
        const auto fader = static_cast<ParamId>(
            static_cast<int>(ParamId::Ace_Stem1_Fader) + i * 2);
        set(fader, 0.75f);
    }
}

} // namespace hem::ui
