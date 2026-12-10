#include "audio/asio/AsioDevice.hpp"

#include "audio/asio/AsioSampleConvert.hpp"

#include <algorithm>
#include <atomic>
#include <bit>
#include <chrono>
#include <cmath>
#include <cstring>
#include <thread>

#if defined(__SSE2__) || defined(_M_X64) || defined(_M_AMD64)
#  include <xmmintrin.h>
#  define HEM_ASIO_HAS_MXCSR 1
#else
#  define HEM_ASIO_HAS_MXCSR 0
#endif

namespace hem::audio {

namespace {

constexpr double kProbeRates[] = {44100.0, 48000.0, 88200.0, 96000.0, 176400.0, 192000.0};

bool sameRate(double a, double b) noexcept { return std::fabs(a - b) < 0.5; }

std::string rateText(double hz) {
    return std::to_string(static_cast<long long>(std::llround(hz))) + " Hz";
}

bool validBufferSize(int size, int minSize, int maxSize, int preferred, int granularity) noexcept {
    if (size <= 0 || size < minSize || size > maxSize) return false;
    if (size == preferred) return true;
    if (minSize == maxSize) return size == minSize;
    if (granularity == -1) return std::has_single_bit(static_cast<unsigned>(size));
    if (granularity > 0)   return (size - minSize) % granularity == 0;
    return false;   // granularity 0: only the preferred size exists
}

// One channel buffer pair as the real-time thread sees it.
struct RtChannel {
    void*          half[2] = {nullptr, nullptr};
    AsioSampleType type    = -1;
    std::size_t    bytesPerSample = 0;
};

// Flush-to-zero / denormals-are-zero for the duration of one callback, so
// decaying tails cannot stall the CPU. The driver thread's own floating
// point mode is put back afterwards.
class DenormalGuard {
public:
#if HEM_ASIO_HAS_MXCSR
    DenormalGuard() noexcept : saved_(_mm_getcsr()) { _mm_setcsr(saved_ | 0x8040u); }
    ~DenormalGuard() { _mm_setcsr(saved_); }
private:
    unsigned int saved_;
#else
    DenormalGuard() noexcept {}
    ~DenormalGuard() {}
#endif
    DenormalGuard(const DenormalGuard&)            = delete;
    DenormalGuard& operator=(const DenormalGuard&) = delete;
};

} // namespace

struct AsioDevice::Impl {
    // --- control-thread state ---------------------------------------------
    AsioDriver*           driver = nullptr;
    std::shared_ptr<void> keepAlive;
    bool                  initialised    = false;
    bool                  buffersCreated = false;
    bool                  running        = false;
    bool                  ownsCallbacks  = false;
    AsioDeviceInfo        info;
    std::string           error;
    std::vector<AsioBufferInfo> bufferInfos;

    // --- real-time state: written in open(), then read-only until close ---
    std::atomic<bool>      rtReady{false};
    AudioRenderFn          render     = nullptr;
    void*                  renderUser = nullptr;
    std::size_t            frames     = 0;
    std::size_t            inCount    = 0;      // engine input channels
    std::size_t            outLeft    = 0;      // index into outs
    std::size_t            outUsed    = 0;      // 1 or 2
    bool                   postOutput = false;
    double                 sampleRate = 0.0;
    std::vector<RtChannel> ins;                 // the inputs in use
    std::vector<RtChannel> outs;                // every driver output
    std::vector<float>     inScratch;           // frames * inCount, interleaved
    std::vector<float>     outScratch;          // frames * 2, interleaved
    std::vector<float>     monoScratch;         // frames, for one-output drivers

    // --- written by the driver's threads, read by the control thread -------
    std::atomic<bool>          reopen{false};
    std::atomic<bool>          latencyChanged{false};
    std::atomic<int>           announcedFrames{0};
    std::atomic<std::uint64_t> xruns{0};
    std::atomic<std::uint64_t> switches{0};

    void processSwitch(AsioLong index) noexcept;
    std::string driverErrorText();
};

namespace {

// The one device the driver callbacks belong to, and how many callbacks
// are executing right now (so close() can wait for them to leave before it
// frees anything).
std::atomic<AsioDevice::Impl*> g_active{nullptr};
std::atomic<int>               g_inCallback{0};

struct CallbackScope {
    CallbackScope() noexcept  { g_inCallback.fetch_add(1); }
    ~CallbackScope()          { g_inCallback.fetch_sub(1); }
    CallbackScope(const CallbackScope&)            = delete;
    CallbackScope& operator=(const CallbackScope&) = delete;
};

void HEM_ASIO_CALLBACK onBufferSwitch(AsioLong index, AsioBool /*directProcess*/) {
    CallbackScope scope;
    AsioDevice::Impl* d = g_active.load();
    if (!d || !d->rtReady.load(std::memory_order_acquire)) return;
    d->processSwitch(index);
}

AsioTime* HEM_ASIO_CALLBACK onBufferSwitchTimeInfo(AsioTime* /*params*/, AsioLong index,
                                                   AsioBool directProcess) {
    onBufferSwitch(index, directProcess);
    return nullptr;
}

void HEM_ASIO_CALLBACK onSampleRateDidChange(AsioSampleRate sampleRate) {
    CallbackScope scope;
    AsioDevice::Impl* d = g_active.load();
    if (!d || !d->rtReady.load(std::memory_order_acquire)) return;
    // The engine runs at a fixed rate: a different rate means the device
    // has to be reopened (and the rate set back, or the open fails with a
    // clear message).
    if (!sameRate(sampleRate, d->sampleRate)) d->reopen.store(true);
}

AsioLong HEM_ASIO_CALLBACK onAsioMessage(AsioLong selector, AsioLong value,
                                         void* /*message*/, double* /*opt*/) {
    CallbackScope scope;
    AsioDevice::Impl* d = g_active.load();
    switch (selector) {
        case kAsioSelectorSupported:
            switch (value) {
                case kAsioEngineVersion:
                case kAsioResetRequest:
                case kAsioBufferSizeChange:
                case kAsioResyncRequest:
                case kAsioLatenciesChanged:
                case kAsioSupportsTimeInfo:
                case kAsioOverload:
                    return 1;
                default:
                    return 0;
            }
        case kAsioEngineVersion:
            return 2;
        case kAsioResetRequest:
            // Never tear down here: this may be the driver's own thread.
            // The UI thread polls the flag and reopens.
            if (d) d->reopen.store(true);
            return 1;
        case kAsioBufferSizeChange:
            if (d) {
                d->announcedFrames.store(static_cast<int>(value));
                d->reopen.store(true);
            }
            return 1;   // accepted: the buffers are re-created by the reopen
        case kAsioResyncRequest:
            if (d) d->xruns.fetch_add(1, std::memory_order_relaxed);
            return 1;
        case kAsioLatenciesChanged:
            if (d) d->latencyChanged.store(true);
            return 1;
        case kAsioSupportsTimeInfo:
            return 1;   // bufferSwitchTimeInfo is implemented
        case kAsioSupportsTimeCode:
            return 0;
        case kAsioOverload:
            if (d) d->xruns.fetch_add(1, std::memory_order_relaxed);
            return 1;
        default:
            return 0;
    }
}

// Drivers keep the pointer handed to createBuffers, so this lives forever.
AsioCallbacks g_callbacks = {
    &onBufferSwitch,
    &onSampleRateDidChange,
    &onAsioMessage,
    &onBufferSwitchTimeInfo,
};

} // namespace

// The driver's real-time thread. No allocation, no locks, no I/O.
void AsioDevice::Impl::processSwitch(AsioLong index) noexcept {
    if (index != 0 && index != 1) return;
    const auto half = static_cast<std::size_t>(index);
    DenormalGuard denormals;

    // Driver inputs -> interleaved float.
    for (std::size_t c = 0; c < inCount; ++c) {
        asioToFloat(ins[c].type, ins[c].half[half],
                    inScratch.data() + c, inCount, frames);
    }

    render(renderUser, inCount > 0 ? inScratch.data() : nullptr,
           outScratch.data(), frames);

    // Engine stereo -> the chosen driver outputs; every other output of
    // the driver plays silence.
    const float* left  = outScratch.data();
    const float* right = outScratch.data() + 1;
    std::size_t  leftStride = 2;
    if (outUsed == 1) {
        for (std::size_t i = 0; i < frames; ++i)
            monoScratch[i] = 0.5f * (outScratch[2 * i] + outScratch[2 * i + 1]);
        left       = monoScratch.data();
        leftStride = 1;
    }
    for (std::size_t c = 0; c < outs.size(); ++c) {
        const RtChannel& ch = outs[c];
        if (c == outLeft) {
            asioFromFloat(ch.type, left, leftStride, ch.half[half], frames);
        } else if (outUsed == 2 && c == outLeft + 1) {
            asioFromFloat(ch.type, right, 2, ch.half[half], frames);
        } else {
            std::memset(ch.half[half], 0, frames * ch.bytesPerSample);
        }
    }

    if (postOutput) driver->outputReady();
    switches.fetch_add(1, std::memory_order_relaxed);
}

std::string AsioDevice::Impl::driverErrorText() {
    if (!driver) return {};
    char text[256] = {};
    driver->getErrorMessage(text);
    text[sizeof(text) - 1] = '\0';
    return std::string(text);
}

// ---------------------------------------------------------------------------

AsioDevice::AsioDevice() : impl_(std::make_unique<Impl>()) {}

AsioDevice::~AsioDevice() { close(); }

bool AsioDevice::isOpen() const noexcept    { return impl_->buffersCreated; }
bool AsioDevice::isRunning() const noexcept { return impl_->running; }

const AsioDeviceInfo& AsioDevice::info() const noexcept      { return impl_->info; }
const std::string&    AsioDevice::lastError() const noexcept { return impl_->error; }

bool AsioDevice::reopenRequested() const noexcept { return impl_->reopen.load(); }
bool AsioDevice::consumeReopenRequest() noexcept  { return impl_->reopen.exchange(false); }
int  AsioDevice::announcedBufferFrames() const noexcept { return impl_->announcedFrames.load(); }
bool AsioDevice::consumeLatencyChange() noexcept  { return impl_->latencyChanged.exchange(false); }

std::uint64_t AsioDevice::xrunCount() const noexcept {
    return impl_->xruns.load(std::memory_order_relaxed);
}
std::uint64_t AsioDevice::bufferSwitchCount() const noexcept {
    return impl_->switches.load(std::memory_order_relaxed);
}

bool AsioDevice::anyDeviceActive() noexcept { return g_active.load() != nullptr; }

bool AsioDevice::fail(const std::string& message) {
    close();
    impl_->error = message;
    return false;
}

bool AsioDevice::open(AsioDriverInstance instance, const AsioOpenParams& params,
                      AudioRenderFn render, void* renderUser) {
    Impl& d = *impl_;

    if (d.driver) {
        // This device is already in use: the caller's new driver object is
        // not ours to keep, so give its reference back.
        if (instance.driver) instance.driver->Release();
        d.error = "This ASIO device is already open. Close it before opening another driver.";
        return false;
    }
    d.error.clear();
    d.info = AsioDeviceInfo{};
    d.reopen.store(false);
    d.latencyChanged.store(false);
    d.announcedFrames.store(0);
    d.xruns.store(0);
    d.switches.store(0);

    if (!instance.driver) {
        d.error = "No ASIO driver was given to open.";
        return false;
    }
    if (!render) {
        instance.driver->Release();
        d.error = "No audio engine was given to the ASIO device.";
        return false;
    }

    // The driver callbacks have no user pointer: one device at a time.
    Impl* expected = nullptr;
    if (!g_active.compare_exchange_strong(expected, &d)) {
        instance.driver->Release();
        d.error = "Another ASIO device is already open. Only one ASIO driver can run at a time.";
        return false;
    }
    d.ownsCallbacks = true;
    d.driver        = instance.driver;
    d.keepAlive     = std::move(instance.keepAlive);
    d.render        = render;
    d.renderUser    = renderUser;

    // 1. Initialise the driver (this is where it connects to the hardware).
    if (d.driver->init(params.sysHandle) != kAsioTrue) {
        const std::string why = d.driverErrorText();
        return fail("The ASIO driver could not start its hardware" +
                    (why.empty() ? std::string(".") : ": " + why + ".") +
                    " Check that the interface is connected and powered on, and that no "
                    "other program is using it.");
    }
    d.initialised = true;
    {
        char name[256] = {};
        d.driver->getDriverName(name);
        name[sizeof(name) - 1] = '\0';
        d.info.driverName    = name;
        d.info.driverVersion = static_cast<int>(d.driver->getDriverVersion());
    }
    const std::string who =
        d.info.driverName.empty() ? std::string("The ASIO driver")
                                  : "The ASIO driver \"" + d.info.driverName + "\"";

    // 2. Channels.
    AsioLong numIn = 0, numOut = 0;
    if (d.driver->getChannels(&numIn, &numOut) != kAsioOk)
        return fail(who + " did not report its channels.");
    d.info.numInputs  = std::max<int>(0, numIn);
    d.info.numOutputs = std::max<int>(0, numOut);
    if (d.info.numOutputs < 1)
        return fail(who + " has no output channels.");
    if (params.outputChannelOffset < 0 || params.outputChannelOffset >= d.info.numOutputs)
        return fail(who + " has " + std::to_string(d.info.numOutputs) +
                    " output channel(s); output " +
                    std::to_string(params.outputChannelOffset + 1) + " does not exist.");
    const int outUsed = std::min(2, d.info.numOutputs - params.outputChannelOffset);

    int inUsed = std::clamp(params.inputChannels, 0, 2);
    if (d.info.numInputs == 0) inUsed = 0;
    if (inUsed > 0) {
        if (params.inputChannelOffset < 0 || params.inputChannelOffset >= d.info.numInputs)
            return fail(who + " has " + std::to_string(d.info.numInputs) +
                        " input channel(s); input " +
                        std::to_string(params.inputChannelOffset + 1) + " does not exist.");
        inUsed = std::min(inUsed, d.info.numInputs - params.inputChannelOffset);
    }
    if (inUsed < std::clamp(params.inputChannels, 0, 2)) {
        d.info.note += "Recording from " + std::to_string(inUsed) + " input channel(s) (" +
                       std::to_string(std::clamp(params.inputChannels, 0, 2)) +
                       " were asked for). ";
    }
    if (outUsed == 1)
        d.info.note += "Only one output channel is available there, so left and right are "
                       "mixed to mono. ";

    // 3. Buffer sizes on offer.
    const auto readBufferSizes = [&]() -> bool {
        AsioLong mn = 0, mx = 0, pref = 0, gran = 0;
        if (d.driver->getBufferSize(&mn, &mx, &pref, &gran) != kAsioOk) return false;
        d.info.bufferMin         = static_cast<int>(mn);
        d.info.bufferMax         = static_cast<int>(mx);
        d.info.bufferPreferred   = static_cast<int>(pref);
        d.info.bufferGranularity = static_cast<int>(gran);
        return pref > 0;
    };
    if (!readBufferSizes())
        return fail(who + " did not report a usable buffer size.");

    // 4. Sample rate. The engine's rate is fixed; the driver has to run at it.
    for (double rate : kProbeRates) {
        if (d.driver->canSampleRate(rate) == kAsioOk)
            d.info.supportedSampleRates.push_back(rate);
    }
    AsioSampleRate current = 0.0;
    d.driver->getSampleRate(&current);
    if (d.driver->canSampleRate(params.sampleRate) != kAsioOk) {
        return fail(who + " cannot run at " + rateText(params.sampleRate) +
                    ", the rate this project uses" +
                    (current > 0.0 ? " (the interface is set to " + rateText(current) + ")"
                                   : std::string()) +
                    ". Set the interface to " + rateText(params.sampleRate) +
                    " in its control panel, or if it is locked to an external clock, "
                    "change that clock.");
    }
    if (!sameRate(current, params.sampleRate)) {
        if (d.driver->setSampleRate(params.sampleRate) != kAsioOk) {
            const std::string why = d.driverErrorText();
            return fail(who + " refused to switch to " + rateText(params.sampleRate) +
                        (why.empty() ? std::string(".") : ": " + why));
        }
        AsioSampleRate now = 0.0;
        if (d.driver->getSampleRate(&now) != kAsioOk || !sameRate(now, params.sampleRate))
            return fail(who + " did not switch to " + rateText(params.sampleRate) +
                        " (it reports " + rateText(now) + ").");
        // Buffer sizes can depend on the rate: read them again.
        if (!readBufferSizes())
            return fail(who + " did not report a usable buffer size.");
        d.info.note += "Interface switched from " + rateText(current) + " to " +
                       rateText(params.sampleRate) + ". ";
    }
    d.info.sampleRate = params.sampleRate;
    d.sampleRate      = params.sampleRate;

    int bufferFrames = d.info.bufferPreferred;
    if (params.bufferFrames > 0) {
        if (validBufferSize(params.bufferFrames, d.info.bufferMin, d.info.bufferMax,
                            d.info.bufferPreferred, d.info.bufferGranularity)) {
            bufferFrames = params.bufferFrames;
        } else {
            d.info.note += "A buffer of " + std::to_string(params.bufferFrames) +
                           " samples is not offered by the driver; using its preferred " +
                           std::to_string(bufferFrames) + ". ";
        }
    }

    // 5. Sample formats of the channels we will touch.
    const auto channelType = [&](bool isInput, int channel, AsioSampleType& type) -> bool {
        AsioChannelInfo ci{};
        ci.channel = static_cast<AsioLong>(channel);
        ci.isInput = isInput ? kAsioTrue : kAsioFalse;
        ci.type    = -1;
        if (d.driver->getChannelInfo(&ci) != kAsioOk) return false;
        type = ci.type;
        return true;
    };
    d.ins.assign(static_cast<std::size_t>(inUsed), RtChannel{});
    d.outs.assign(static_cast<std::size_t>(d.info.numOutputs), RtChannel{});
    for (int c = 0; c < inUsed; ++c) {
        AsioSampleType type = -1;
        const int channel = params.inputChannelOffset + c;
        if (!channelType(true, channel, type))
            return fail(who + " did not describe input channel " + std::to_string(channel + 1) + ".");
        if (!asioSampleTypeSupported(type))
            return fail(who + " uses a sample format this program does not handle on input " +
                        std::to_string(channel + 1) + ": " + asioSampleTypeName(type) + ".");
        d.ins[static_cast<std::size_t>(c)].type           = type;
        d.ins[static_cast<std::size_t>(c)].bytesPerSample = asioBytesPerSample(type);
    }
    for (int c = 0; c < d.info.numOutputs; ++c) {
        AsioSampleType type = -1;
        if (!channelType(false, c, type))
            return fail(who + " did not describe output channel " + std::to_string(c + 1) + ".");
        if (!asioSampleTypeSupported(type))
            return fail(who + " uses a sample format this program does not handle on output " +
                        std::to_string(c + 1) + ": " + asioSampleTypeName(type) + ".");
        d.outs[static_cast<std::size_t>(c)].type           = type;
        d.outs[static_cast<std::size_t>(c)].bytesPerSample = asioBytesPerSample(type);
    }
    d.info.inputSampleType  = inUsed > 0 ? d.ins[0].type : -1;
    d.info.outputSampleType = d.outs[static_cast<std::size_t>(params.outputChannelOffset)].type;

    // Everything the real-time thread will need, allocated now.
    d.frames  = static_cast<std::size_t>(bufferFrames);
    d.inCount = static_cast<std::size_t>(inUsed);
    d.outLeft = static_cast<std::size_t>(params.outputChannelOffset);
    d.outUsed = static_cast<std::size_t>(outUsed);
    d.inScratch.assign(d.frames * std::max<std::size_t>(d.inCount, 1), 0.0f);
    d.outScratch.assign(d.frames * 2, 0.0f);
    d.monoScratch.assign(d.frames, 0.0f);

    // 6. Buffers: the inputs in use, then every output.
    d.bufferInfos.clear();
    d.bufferInfos.reserve(d.ins.size() + d.outs.size());
    for (int c = 0; c < inUsed; ++c) {
        AsioBufferInfo bi{};
        bi.isInput    = kAsioTrue;
        bi.channelNum = static_cast<AsioLong>(params.inputChannelOffset + c);
        d.bufferInfos.push_back(bi);
    }
    for (int c = 0; c < d.info.numOutputs; ++c) {
        AsioBufferInfo bi{};
        bi.isInput    = kAsioFalse;
        bi.channelNum = static_cast<AsioLong>(c);
        d.bufferInfos.push_back(bi);
    }
    const AsioError created =
        d.driver->createBuffers(d.bufferInfos.data(),
                                static_cast<AsioLong>(d.bufferInfos.size()),
                                static_cast<AsioLong>(bufferFrames), &g_callbacks);
    if (created != kAsioOk) {
        const std::string why = d.driverErrorText();
        return fail(who + " could not set up its audio buffers (" +
                    std::to_string(bufferFrames) + " samples)" +
                    (why.empty() ? std::string(".") : ": " + why));
    }
    d.buffersCreated = true;
    for (std::size_t i = 0; i < d.bufferInfos.size(); ++i) {
        const AsioBufferInfo& bi = d.bufferInfos[i];
        if (!bi.buffers[0] || !bi.buffers[1])
            return fail(who + " returned an empty audio buffer for a channel.");
        RtChannel& ch = (i < d.ins.size()) ? d.ins[i] : d.outs[i - d.ins.size()];
        ch.half[0] = bi.buffers[0];
        ch.half[1] = bi.buffers[1];
    }
    // Start from silence in both halves of every output.
    for (const RtChannel& ch : d.outs) {
        std::memset(ch.half[0], 0, d.frames * ch.bytesPerSample);
        std::memset(ch.half[1], 0, d.frames * ch.bytesPerSample);
    }

    // Some drivers want to be told when the output half has been filled.
    // Asking once here is how a host finds out; it is repeated after every
    // buffer only if the driver says it supports it.
    d.postOutput           = (d.driver->outputReady() == kAsioOk);
    d.info.usesOutputReady = d.postOutput;

    // 7. Latencies (valid only once the buffers exist).
    d.info.bufferFrames        = bufferFrames;
    d.info.inputChannels       = inUsed;
    d.info.outputChannels      = outUsed;
    d.info.inputChannelOffset  = inUsed > 0 ? params.inputChannelOffset : 0;
    d.info.outputChannelOffset = params.outputChannelOffset;
    if (!refreshLatencies())
        d.info.note += "The driver did not report its latency. ";

    d.rtReady.store(true, std::memory_order_release);
    return true;
}

bool AsioDevice::refreshLatencies() {
    Impl& d = *impl_;
    if (!d.driver || !d.buffersCreated) return false;
    AsioLong in = 0, out = 0;
    if (d.driver->getLatencies(&in, &out) != kAsioOk) {
        d.info.inputLatencyFrames  = 0;
        d.info.outputLatencyFrames = 0;
        return false;
    }
    d.info.inputLatencyFrames  = std::max<int>(0, in);
    d.info.outputLatencyFrames = std::max<int>(0, out);
    return true;
}

bool AsioDevice::start() {
    Impl& d = *impl_;
    if (!d.driver || !d.buffersCreated) {
        d.error = "The ASIO device is not open.";
        return false;
    }
    if (d.running) return true;
    if (d.driver->start() != kAsioOk) {
        const std::string why = d.driverErrorText();
        d.error = "The ASIO driver did not start playing" +
                  (why.empty() ? std::string(".") : ": " + why);
        return false;
    }
    d.running = true;
    return true;
}

void AsioDevice::stop() {
    Impl& d = *impl_;
    if (d.driver && d.running) d.driver->stop();
    d.running = false;
}

void AsioDevice::close() {
    Impl& d = *impl_;

    // 1. Stop the stream.
    if (d.driver && d.running) d.driver->stop();
    d.running = false;

    // 2. Cut the callbacks off from this device and wait until any that is
    //    still executing has left, so nothing below is freed under it.
    d.rtReady.store(false, std::memory_order_release);
    if (d.ownsCallbacks) {
        Impl* self = &d;
        g_active.compare_exchange_strong(self, nullptr);
        d.ownsCallbacks = false;
        const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(2);
        while (g_inCallback.load() != 0 && std::chrono::steady_clock::now() < deadline)
            std::this_thread::yield();
    }

    // 3. Give the buffers back, then the driver itself.
    if (d.driver) {
        if (d.buffersCreated) d.driver->disposeBuffers();
        d.buffersCreated = false;
        d.driver->Release();
        d.driver = nullptr;
    }
    d.buffersCreated = false;
    d.initialised    = false;
    d.keepAlive.reset();

    d.bufferInfos.clear();
    d.ins.clear();
    d.outs.clear();
}

bool AsioDevice::showControlPanel() {
    Impl& d = *impl_;
    if (!d.driver || !d.initialised) return false;
    return d.driver->controlPanel() == kAsioOk;
}

} // namespace hem::audio
