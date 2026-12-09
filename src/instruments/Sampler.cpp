#include "instruments/Sampler.hpp"
#include "midi/MidiNote.hpp"

#include <algorithm>
#include <cmath>
#include <vector>

namespace hem::instruments {

void Sampler::setSampleRate(double sr) {
    sampleRate_ = (sr > 0.0) ? sr : 48000.0;
    for (auto& v : voices_) {
        v.env.setSampleRate(sampleRate_);
        v.filt.setSampleRate(sampleRate_);
    }
}

void Sampler::addLayer(SampleLayer layer) {
    layers_.push_back(std::move(layer));
}

void Sampler::pickLayerFor(std::uint8_t /*pitch*/, std::uint8_t velocity,
                           const SampleLayer*& outLayer, std::size_t& outIndex) {
    outLayer = nullptr;
    outIndex = 0;

    // Collect all layers whose velocity range contains `velocity`.
    std::vector<std::size_t> candidates;
    candidates.reserve(layers_.size());
    for (std::size_t i = 0; i < layers_.size(); ++i) {
        const auto& L = layers_[i];
        if (velocity >= L.minVelocity && velocity <= L.maxVelocity)
            candidates.push_back(i);
    }
    if (candidates.empty()) return;

    const std::size_t chosen = candidates[roundRobinCursor_ % candidates.size()];
    roundRobinCursor_ = (roundRobinCursor_ + 1) % candidates.size();
    outLayer = &layers_[chosen];
    outIndex = chosen;
}

void Sampler::noteOn(std::uint8_t pitch, std::uint8_t velocity) {
    const SampleLayer* layer = nullptr;
    std::size_t idx = 0;
    pickLayerFor(pitch, velocity, layer, idx);
    if (!layer) return;

    for (auto& v : voices_) {
        if (v.active) continue;
        v.active   = true;
        v.pitch    = pitch;
        v.velocity = velocity;
        v.layer    = layer;
        v.phase    = 0.0;
        const double noteHz = static_cast<double>(hem::midi::midiToHz(pitch));
        const double rateRatio = noteHz / static_cast<double>(layer->rootHz);
        v.step = rateRatio * (static_cast<double>(layer->sampleRate) / sampleRate_);
        v.env.setSampleRate(sampleRate_);
        v.env.setAttack(atk_); v.env.setDecay(dec_);
        v.env.setSustain(sus_); v.env.setRelease(rel_);
        v.env.noteOn();
        v.filt.setSampleRate(sampleRate_);
        v.filt.set(filterMode_, filterFreq_, filterQ_);
        v.filt.reset();
        v.released = false;
        return;
    }
}

void Sampler::noteOff(std::uint8_t pitch) {
    for (auto& v : voices_) {
        if (v.active && v.pitch == pitch && !v.released) {
            v.env.noteOff();
            v.released = true;
        }
    }
}

void Sampler::allNotesOff() noexcept {
    for (auto& v : voices_) {
        if (v.active) { v.env.noteOff(); v.released = true; }
    }
}

int Sampler::activeVoices() const noexcept {
    int n = 0;
    for (const auto& v : voices_) if (v.active) ++n;
    return n;
}

void Sampler::render(float* outStereo, std::size_t frames) noexcept {
    for (std::size_t i = 0; i < frames * 2; ++i) outStereo[i] = 0.0f;

    for (auto& v : voices_) {
        if (!v.active || !v.layer) continue;
        const SampleLayer& L = *v.layer;
        const auto& src = L.samples;
        const int chans = L.numChannels;
        const double length = static_cast<double>(src.size() / static_cast<std::size_t>(chans));

        for (std::size_t i = 0; i < frames; ++i) {
            if (v.phase >= length) {
                if (L.loopEnabled && L.loopEnd > L.loopStart) {
                    const double loopLen = static_cast<double>(L.loopEnd - L.loopStart);
                    v.phase = static_cast<double>(L.loopStart) +
                              std::fmod(v.phase - static_cast<double>(L.loopStart), loopLen);
                } else {
                    v.active = false;
                    break;
                }
            }

            const std::size_t i0 = static_cast<std::size_t>(v.phase);
            const double frac = v.phase - static_cast<double>(i0);
            const std::size_t i1 = (i0 + 1 < src.size() / static_cast<std::size_t>(chans)) ? i0 + 1 : i0;

            float l = 0.0f, r = 0.0f;
            const float fracF = static_cast<float>(frac);
            if (chans == 1) {
                const float s0 = src[i0];
                const float s1 = src[i1];
                const float s  = s0 + (s1 - s0) * fracF;
                l = s; r = s;
            } else {
                const float l0 = src[i0 * 2 + 0];
                const float r0 = src[i0 * 2 + 1];
                const float l1 = src[i1 * 2 + 0];
                const float r1 = src[i1 * 2 + 1];
                l = l0 + (l1 - l0) * fracF;
                r = r0 + (r1 - r0) * fracF;
            }

            const float e    = v.env.tick();
            const float gain = e * (static_cast<float>(v.velocity) / 127.0f);
            l = v.filt.process(l) * gain;
            r = v.filt.process(r) * gain;

            outStereo[i * 2 + 0] += l;
            outStereo[i * 2 + 1] += r;

            v.phase += v.step;
            if (v.env.isIdle()) { v.active = false; break; }
        }
    }
}

} // namespace hem::instruments
