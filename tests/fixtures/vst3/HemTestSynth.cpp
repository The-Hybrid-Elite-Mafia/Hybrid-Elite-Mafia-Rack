// HemTestSynth.vst3 -- test fixture, built from source with the Steinberg SDK.
//
// A one-voice sine instrument with exactly predictable output: note-on
// starts a sine at the note's pitch (from phase 0, at the event's sample
// position), note-off for that note stops it at once. It is a "one-piece"
// plugin (audio and controls in the same object), has no audio input, and
// tells the host that MIDI CC 7 drives Level and pitch bend drives Bend.

#include "HemTestIds.hpp"

#include "base/source/fstreamer.h"
#include "pluginterfaces/base/ibstream.h"
#include "pluginterfaces/vst/ivstevents.h"
#include "pluginterfaces/vst/ivstmidicontrollers.h"
#include "pluginterfaces/vst/ivstparameterchanges.h"
#include "public.sdk/source/main/pluginfactory.h"
#include "public.sdk/source/vst/vstsinglecomponenteffect.h"

#include <algorithm>
#include <atomic>
#include <cmath>

namespace {

using namespace Steinberg;
namespace fx = hem::test::fixture;

const FUID kSynthUid(0x48454D54, 0x53594E54, 0x48534E47, 0x00000001);

constexpr double kTwoPi = 6.283185307179586476925286766559;

// Steinberg's COM-style interfaces have no virtual destructor by design
// (objects are destroyed through release()), which trips -Wnon-virtual-dtor.
#if defined(__GNUC__)
#  pragma GCC diagnostic push
#  pragma GCC diagnostic ignored "-Wnon-virtual-dtor"
#endif

class TestSynth final : public Vst::SingleComponentEffect, public Vst::IMidiMapping {
public:
    static FUnknown* create(void*) {
        return static_cast<Vst::IAudioProcessor*>(new TestSynth());
    }

    tresult PLUGIN_API initialize(FUnknown* context) override {
        const tresult result = SingleComponentEffect::initialize(context);
        if (result != kResultOk) return result;
        addEventInput(STR16("MIDI In"), 16);
        addAudioOutput(STR16("Out"), Vst::SpeakerArr::kStereo);
        parameters.addParameter(STR16("Level"), nullptr, 0, 1.0,
                                Vst::ParameterInfo::kCanAutomate,
                                static_cast<int32>(fx::kLevelParam));
        parameters.addParameter(STR16("Bend"), nullptr, 0, 0.5,
                                Vst::ParameterInfo::kCanAutomate,
                                static_cast<int32>(fx::kBendParam));
        return kResultOk;
    }

    tresult PLUGIN_API setupProcessing(Vst::ProcessSetup& setup) override {
        sampleRate_ = setup.sampleRate;
        return SingleComponentEffect::setupProcessing(setup);
    }

    tresult PLUGIN_API setActive(TBool state) override {
        sounding_ = false;
        phase_    = 0.0;
        return SingleComponentEffect::setActive(state);
    }

    tresult PLUGIN_API process(Vst::ProcessData& data) override {
        if (data.inputParameterChanges != nullptr) {
            const int32 count = data.inputParameterChanges->getParameterCount();
            for (int32 i = 0; i < count; ++i) {
                Vst::IParamValueQueue* queue = data.inputParameterChanges->getParameterData(i);
                if (queue == nullptr) continue;
                int32           offset = 0;
                Vst::ParamValue value  = 0.0;
                if (queue->getPoint(queue->getPointCount() - 1, offset, value) != kResultOk)
                    continue;
                if (queue->getParameterId() == fx::kLevelParam)
                    level_.store(value, std::memory_order_relaxed);
                if (queue->getParameterId() == fx::kBendParam)
                    bend_.store(value, std::memory_order_relaxed);
            }
        }

        const bool  hasAudio = data.numSamples > 0 && data.numOutputs > 0 &&
                               data.outputs[0].numChannels >= 2;
        float*      left     = hasAudio ? data.outputs[0].channelBuffers32[0] : nullptr;
        float*      right    = hasAudio ? data.outputs[0].channelBuffers32[1] : nullptr;
        const int32 total    = hasAudio ? data.numSamples : 0;
        int32       done     = 0;

        const int32 eventCount = data.inputEvents != nullptr ? data.inputEvents->getEventCount() : 0;
        for (int32 i = 0; i < eventCount; ++i) {
            Vst::Event event{};
            if (data.inputEvents->getEvent(i, event) != kResultOk) continue;
            const int32 at = std::clamp(event.sampleOffset, done, total);
            render(left, right, done, at);
            done = at;
            if (event.type == Vst::Event::kNoteOnEvent) {
                sounding_ = true;
                note_     = event.noteOn.pitch;
                velocity_ = static_cast<double>(event.noteOn.velocity);
                phase_    = 0.0;
            } else if (event.type == Vst::Event::kNoteOffEvent) {
                if (sounding_ && event.noteOff.pitch == note_) sounding_ = false;
            }
        }
        render(left, right, done, total);
        return kResultOk;
    }

    // The audio part's state: the Level value.
    tresult PLUGIN_API setState(IBStream* state) override {
        IBStreamer streamer(state, kLittleEndian);
        double     level = 1.0;
        if (!streamer.readDouble(level)) return kResultFalse;
        level = std::clamp(level, 0.0, 1.0);
        level_.store(level, std::memory_order_relaxed);
        setParamNormalized(fx::kLevelParam, level);
        return kResultOk;
    }

    tresult PLUGIN_API getState(IBStream* state) override {
        IBStreamer streamer(state, kLittleEndian);
        return streamer.writeDouble(level_.load(std::memory_order_relaxed)) ? kResultOk
                                                                              : kResultFalse;
    }

    // ---- IMidiMapping: which controller moves which parameter -------------
    tresult PLUGIN_API getMidiControllerAssignment(int32 busIndex, int16 /*channel*/,
                                                   Vst::CtrlNumber controller,
                                                   Vst::ParamID&   id) override {
        if (busIndex != 0) return kResultFalse;
        if (controller == Vst::kCtrlVolume) {
            id = fx::kLevelParam;
            return kResultTrue;
        }
        if (controller == Vst::kPitchBend) {
            id = fx::kBendParam;
            return kResultTrue;
        }
        return kResultFalse;
    }

    tresult PLUGIN_API queryInterface(const TUID interfaceId, void** obj) override {
        if (FUnknownPrivate::iidEqual(interfaceId, Vst::IMidiMapping::iid)) {
            addRef();
            *obj = static_cast<Vst::IMidiMapping*>(this);
            return kResultOk;
        }
        return SingleComponentEffect::queryInterface(interfaceId, obj);
    }
    uint32 PLUGIN_API addRef() override { return SingleComponentEffect::addRef(); }
    uint32 PLUGIN_API release() override { return SingleComponentEffect::release(); }

private:
    void render(float* left, float* right, int32 from, int32 to) noexcept {
        if (left == nullptr || right == nullptr || to <= from) return;
        if (!sounding_) {
            std::fill(left + from, left + to, 0.0f);
            std::fill(right + from, right + to, 0.0f);
            return;
        }
        const double bendSemitones =
            (bend_.load(std::memory_order_relaxed) - 0.5) * 2.0 * fx::kBendRangeSemitones;
        const double hz = 440.0 * std::pow(2.0, (static_cast<double>(note_) - 69.0 +
                                                 bendSemitones) / 12.0);
        const double step = kTwoPi * hz / sampleRate_;
        const double peak = velocity_ * level_.load(std::memory_order_relaxed) *
                            static_cast<double>(fx::kSynthPeak);
        for (int32 i = from; i < to; ++i) {
            const float sample = static_cast<float>(std::sin(phase_) * peak);
            left[i]  = sample;
            right[i] = sample;
            phase_ += step;
            if (phase_ >= kTwoPi) phase_ -= kTwoPi;
        }
    }

    double              sampleRate_ = 48000.0;
    std::atomic<double> level_{1.0};
    std::atomic<double> bend_{0.5};
    bool                sounding_ = false;
    int16               note_     = 0;
    double              velocity_ = 0.0;
    double              phase_    = 0.0;
};

#if defined(__GNUC__)
#  pragma GCC diagnostic pop
#endif

} // namespace

SMTG_EXPORT_SYMBOL Steinberg::IPluginFactory* PLUGIN_API GetPluginFactory() {
    using namespace Steinberg;
    if (gPluginFactory != nullptr) {
        gPluginFactory->addRef();
        return gPluginFactory;
    }
    static PFactoryInfo factoryInfo(fx::kVendor, "", "", Vst::kDefaultFactoryFlags);
    gPluginFactory = new CPluginFactory(factoryInfo);

    static PClassInfo2 synthClass(kSynthUid.toTUID(), PClassInfo::kManyInstances,
                                  kVstAudioEffectClass, fx::kSynthName, 0, "Instrument|Synth",
                                  fx::kVendor, "1.0.0", kVstVersionString);
    gPluginFactory->registerClass(&synthClass, &TestSynth::create);
    return gPluginFactory;
}
