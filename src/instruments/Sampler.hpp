#pragma once

#include "dsp/Adsr.hpp"
#include "dsp/Biquad.hpp"

#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace hem::instruments {

// One raw WAV layer in the sampler. Mono or stereo; always stored as
// interleaved float32 for RT playback. rootHz tells the engine the
// natural pitch so pitch-shifting by playback rate is correct.
struct SampleLayer {
    std::string             name;
    int                     numChannels = 1;
    int                     sampleRate  = 48000;
    float                   rootHz      = 440.0f;
    std::uint8_t            minVelocity = 0;
    std::uint8_t            maxVelocity = 127;
    std::vector<float>      samples;             // interleaved frames
    bool                    loopEnabled = false;
    std::int64_t            loopStart   = 0;
    std::int64_t            loopEnd     = 0;
};

// Basic polyphonic sample engine with velocity layers, round-robin and
// ADSR + filter envelope. Mono+stereo output; up to 16 simultaneous voices.
class Sampler {
public:
    Sampler() { setSampleRate(48000.0); }

    void setSampleRate(double sr);
    double sampleRate() const noexcept { return sampleRate_; }

    // Add a layer. Multiple layers whose velocity ranges overlap become
    // round-robin alternates for that velocity range.
    void addLayer(SampleLayer layer);
    std::size_t numLayers() const noexcept { return layers_.size(); }

    void setEnvelope(float atkSec, float decSec, float sustainLvl, float relSec) noexcept {
        atk_ = atkSec; dec_ = decSec; sus_ = sustainLvl; rel_ = relSec;
    }

    void setFilter(hem::dsp::BiquadMode mode, float freqHz, float q) noexcept {
        filterMode_ = mode; filterFreq_ = freqHz; filterQ_ = q;
    }

    void noteOn (std::uint8_t pitch, std::uint8_t velocity);
    void noteOff(std::uint8_t pitch);
    void allNotesOff() noexcept;
    int  activeVoices() const noexcept;

    // Render `frames` samples into interleaved stereo output (L,R,L,R,...).
    void render(float* outStereo, std::size_t frames) noexcept;

private:
    struct Voice {
        bool                active = false;
        std::uint8_t        pitch = 0;
        std::uint8_t        velocity = 0;
        const SampleLayer*  layer = nullptr;
        double              phase = 0.0;
        double              step  = 1.0;
        hem::dsp::Adsr      env;
        hem::dsp::Biquad    filt;
        bool                released = false;
    };

    void pickLayerFor(std::uint8_t pitch, std::uint8_t velocity,
                      const SampleLayer*& outLayer,
                      std::size_t& outIndex);

    double                         sampleRate_   = 48000.0;
    std::vector<SampleLayer>       layers_;
    std::array<Voice, 16>          voices_{};
    float atk_ = 0.005f, dec_ = 0.100f, sus_ = 0.8f, rel_ = 0.200f;
    hem::dsp::BiquadMode           filterMode_  = hem::dsp::BiquadMode::LowPass;
    float                          filterFreq_  = 20000.0f;
    float                          filterQ_     = 0.707f;
    std::size_t                    roundRobinCursor_ = 0;
};

} // namespace hem::instruments
