// ASIO host + device selection gates.
//
// No real ASIO driver exists on the build machines, so the host is driven
// by a fake in-process driver object that has the same vtable layout as a
// real one and behaves like one: it owns the double buffers, answers the
// same queries, and calls the host's callbacks from its own thread. The
// gates check what the host actually did to that driver, with numbers.

#include "AllocProbe.hpp"
#include "TestKit.hpp"

#include "audio/AudioIo.hpp"
#include "audio/asio/AsioAbi.hpp"
#include "audio/asio/AsioDevice.hpp"
#include "audio/asio/AsioDriverRegistry.hpp"
#include "audio/asio/AsioSampleConvert.hpp"
#include "daw/Timeline.hpp"
#include "ui/ControlManifest.hpp"
#include "ui/EngineGlue.hpp"
#include "ui/ParamBus.hpp"

#if defined(HEM_HAS_MINIAUDIO)
#  include "audio/DeviceManager.hpp"
#endif

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <memory>
#include <string>
#include <thread>
#include <vector>

namespace hem::test {

namespace {

using namespace hem::audio;
using hem::ui::ParamId;

constexpr int kSr = 48000;

// ---------------------------------------------------------------------------
// The fake driver.
// ---------------------------------------------------------------------------

struct FakeConfig {
    int            numIn  = 2;
    int            numOut = 2;
    AsioSampleType type   = kAsioSampleInt32LSB;
    int bufMin = 64, bufMax = 4096, bufPref = 256, bufGran = -1;
    double              rate  = 48000.0;
    std::vector<double> rates = {44100.0, 48000.0};
    int  inLatency  = 137;
    int  outLatency = 291;
    bool outputReadySupported = true;
    bool failInit   = false;
    bool failCreate = false;
    bool useTimeInfo = false;   // call bufferSwitchTimeInfo instead of bufferSwitch
    bool freeRun     = false;   // start() launches a thread that switches buffers nonstop
    bool rude        = false;   // that thread keeps calling back after stop(), until dispose
    std::string name = "Fake F-5A ASIO";
};

class FakeAsioDriver final : public AsioDriver {
public:
    explicit FakeAsioDriver(FakeConfig c) : cfg(std::move(c)) {
        ins.resize(static_cast<std::size_t>(cfg.numIn));
        outs.resize(static_cast<std::size_t>(cfg.numOut));
    }
    ~FakeAsioDriver() { joinRunner(); }

    FakeAsioDriver(const FakeAsioDriver&)            = delete;
    FakeAsioDriver& operator=(const FakeAsioDriver&) = delete;

    struct Chan {
        std::vector<unsigned char> half[2];
        bool created = false;
    };

    FakeConfig               cfg;
    std::vector<std::string> log;          // control-thread calls, in order
    std::vector<Chan>        ins, outs;
    std::vector<int>         createdInputs, createdOutputs;
    int   refs            = 1;
    bool  released        = false;
    bool  initialised     = false;
    bool  buffersAllocated = false;
    bool  started         = false;
    int   createdFrames   = 0;
    void* sysHandleSeen   = nullptr;
    AsioCallbacks* callbacks = nullptr;
    int   hostEngineVersion    = -1;
    int   hostSupportsTimeInfo = -1;
    std::atomic<int>  outputReadyCalls{0};
    std::atomic<int>  controlPanelCalls{0};
    std::atomic<std::uint64_t> runnerSwitches{0};
    std::atomic<std::uint64_t> runnerAllocs{0}, runnerFrees{0};

    std::size_t bps() const { return asioBytesPerSample(cfg.type); }

    // --- COM base ----------------------------------------------------------
    std::int32_t HEM_ASIO_COM_CALL QueryInterface(const AsioGuid&, void** object) override {
        if (object) *object = nullptr;
        return static_cast<std::int32_t>(0x80004002u);   // no such interface
    }
    std::uint32_t HEM_ASIO_COM_CALL AddRef() override {
        return static_cast<std::uint32_t>(++refs);
    }
    std::uint32_t HEM_ASIO_COM_CALL Release() override {
        --refs;
        if (refs == 0) {
            joinRunner();
            released = true;
            log.push_back("Release");
        }
        return static_cast<std::uint32_t>(refs);
    }

    // --- driver interface --------------------------------------------------
    AsioBool init(void* sysHandle) override {
        log.push_back("init");
        sysHandleSeen = sysHandle;
        if (cfg.failInit) return kAsioFalse;
        initialised = true;
        return kAsioTrue;
    }
    void getDriverName(char* name) override {
        std::strncpy(name, cfg.name.c_str(), kAsioDriverNameChars - 1);
        name[kAsioDriverNameChars - 1] = '\0';
    }
    AsioLong getDriverVersion() override { return 7; }
    void getErrorMessage(char* text) override {
        std::strncpy(text, "fake hardware says no", kAsioErrorMessageChars - 1);
        text[kAsioErrorMessageChars - 1] = '\0';
    }
    AsioError start() override {
        log.push_back("start");
        if (!buffersAllocated) return kAsioErrNotPresent;
        started = true;
        if (cfg.freeRun) {
            stopRunner.store(false);
            runner = std::thread([this] { runLoop(); });
        }
        return kAsioOk;
    }
    AsioError stop() override {
        log.push_back("stop");
        started = false;
        if (!cfg.rude) joinRunner();
        return kAsioOk;
    }
    AsioError getChannels(AsioLong* numInputs, AsioLong* numOutputs) override {
        log.push_back("getChannels");
        *numInputs  = cfg.numIn;
        *numOutputs = cfg.numOut;
        return kAsioOk;
    }
    AsioError getLatencies(AsioLong* inputLatency, AsioLong* outputLatency) override {
        log.push_back("getLatencies");
        if (!buffersAllocated) return kAsioErrNotPresent;
        *inputLatency  = cfg.inLatency;
        *outputLatency = cfg.outLatency;
        return kAsioOk;
    }
    AsioError getBufferSize(AsioLong* minSize, AsioLong* maxSize,
                            AsioLong* preferredSize, AsioLong* granularity) override {
        log.push_back("getBufferSize");
        *minSize       = cfg.bufMin;
        *maxSize       = cfg.bufMax;
        *preferredSize = cfg.bufPref;
        *granularity   = cfg.bufGran;
        return kAsioOk;
    }
    AsioError canSampleRate(AsioSampleRate sampleRate) override {
        log.push_back("canSampleRate");
        for (double r : cfg.rates)
            if (std::fabs(r - sampleRate) < 0.5) return kAsioOk;
        return kAsioErrNoClock;
    }
    AsioError getSampleRate(AsioSampleRate* sampleRate) override {
        log.push_back("getSampleRate");
        *sampleRate = cfg.rate;
        return kAsioOk;
    }
    AsioError setSampleRate(AsioSampleRate sampleRate) override {
        log.push_back("setSampleRate");
        if (canSampleRateQuiet(sampleRate)) {
            cfg.rate = sampleRate;
            return kAsioOk;
        }
        return kAsioErrNoClock;
    }
    AsioError getClockSources(AsioClockSource* clocks, AsioLong* numSources) override {
        if (clocks && numSources && *numSources > 0) {
            *clocks = AsioClockSource{};
            clocks->isCurrentSource = kAsioTrue;
            std::strncpy(clocks->name, "Internal", sizeof(clocks->name) - 1);
            *numSources = 1;
        }
        return kAsioOk;
    }
    AsioError setClockSource(AsioLong) override { return kAsioOk; }
    AsioError getSamplePosition(AsioSamples* samplePos, AsioTimeStamp* timeStamp) override {
        *samplePos = AsioSamples{};
        *timeStamp = AsioTimeStamp{};
        return kAsioOk;
    }
    AsioError getChannelInfo(AsioChannelInfo* info) override {
        log.push_back("getChannelInfo");
        const int limit = info->isInput ? cfg.numIn : cfg.numOut;
        if (info->channel < 0 || info->channel >= limit) return kAsioErrInvalidParam;
        info->isActive     = kAsioFalse;
        info->channelGroup = 0;
        info->type         = cfg.type;
        std::strncpy(info->name, "ch", sizeof(info->name) - 1);
        return kAsioOk;
    }
    AsioError createBuffers(AsioBufferInfo* bufferInfos, AsioLong numChannels,
                            AsioLong bufferSize, AsioCallbacks* cb) override {
        log.push_back("createBuffers");
        if (!bufferInfos || !cb || numChannels <= 0) return kAsioErrInvalidParam;
        if (cfg.failCreate) return kAsioErrNoMemory;
        if (bufferSize < cfg.bufMin || bufferSize > cfg.bufMax) return kAsioErrInvalidMode;
        if (bufferSize < 1 || bufferSize > 1048576) return kAsioErrInvalidMode;
        const std::size_t bytes = static_cast<std::size_t>(bufferSize) * bps();
        for (AsioLong i = 0; i < numChannels; ++i) {
            AsioBufferInfo& bi = bufferInfos[i];
            auto& list = bi.isInput ? ins : outs;
            if (bi.channelNum < 0 || static_cast<std::size_t>(bi.channelNum) >= list.size())
                return kAsioErrInvalidParam;
            Chan& ch = list[static_cast<std::size_t>(bi.channelNum)];
            ch.half[0] = std::vector<unsigned char>(bytes, 0xEE);   // garbage until the host clears it
            ch.half[1] = std::vector<unsigned char>(bytes, 0xEE);
            ch.created = true;
            bi.buffers[0] = ch.half[0].data();
            bi.buffers[1] = ch.half[1].data();
            (bi.isInput ? createdInputs : createdOutputs).push_back(bi.channelNum);
        }
        callbacks        = cb;
        createdFrames    = bufferSize;
        buffersAllocated = true;
        // Like a real driver: ask the host what it understands.
        hostEngineVersion    = cb->asioMessage(kAsioEngineVersion, 0, nullptr, nullptr);
        hostSupportsTimeInfo = cb->asioMessage(kAsioSupportsTimeInfo, 0, nullptr, nullptr);
        return kAsioOk;
    }
    AsioError disposeBuffers() override {
        log.push_back("disposeBuffers");
        if (!buffersAllocated) return kAsioErrInvalidMode;
        if (onDispose) onDispose();   // the runner thread may still be calling back here
        joinRunner();
        for (auto* list : {&ins, &outs}) {
            for (Chan& ch : *list) {
                ch.half[0] = {};
                ch.half[1] = {};
                ch.created = false;
            }
        }
        buffersAllocated = false;
        return kAsioOk;
    }
    AsioError controlPanel() override {
        controlPanelCalls.fetch_add(1);
        return kAsioOk;
    }
    AsioError future(AsioLong, void*) override { return kAsioErrNotPresent; }
    AsioError outputReady() override {
        outputReadyCalls.fetch_add(1);
        return cfg.outputReadySupported ? kAsioOk : kAsioErrNotPresent;
    }

    // --- test controls -----------------------------------------------------
    // Runs `count` buffer switches on a separate thread, alternating the
    // double-buffer half, and returns that thread's heap activity.
    template <typename Before, typename After>
    AllocCounts pump(int count, Before before, After after) {
        AllocCounts delta{};
        std::thread driverThread([&] {
            const AllocCounts h0 = threadAllocCounts();
            for (int k = 0; k < count; ++k) {
                const int half = nextHalf;
                before(k, half);
                switchOnce(half);
                after(k, half);
                nextHalf ^= 1;
            }
            const AllocCounts h1 = threadAllocCounts();
            delta.allocs = h1.allocs - h0.allocs;
            delta.frees  = h1.frees - h0.frees;
        });
        driverThread.join();
        return delta;
    }
    AllocCounts pump(int count) {
        return pump(count, [](int, int) {}, [](int, int) {});
    }

    // Sends a message to the host from a separate (driver) thread.
    AsioLong messageFromDriverThread(AsioLong selector, AsioLong value) {
        AsioLong answer = -1;
        std::thread t([&] { answer = callbacks->asioMessage(selector, value, nullptr, nullptr); });
        t.join();
        return answer;
    }
    void rateChangeFromDriverThread(double rate) {
        std::thread t([&] { callbacks->sampleRateDidChange(rate); });
        t.join();
    }

    void fillOutputs(unsigned char byte) {
        for (Chan& ch : outs) {
            std::fill(ch.half[0].begin(), ch.half[0].end(), byte);
            std::fill(ch.half[1].begin(), ch.half[1].end(), byte);
        }
    }
    bool halfIsAll(const Chan& ch, int half, unsigned char byte) const {
        const auto& v = ch.half[half];
        return !v.empty() &&
               std::all_of(v.begin(), v.end(), [&](unsigned char b) { return b == byte; });
    }

    int nextHalf = 0;
    std::function<void()> onDispose;

private:
    bool canSampleRateQuiet(double sampleRate) const {
        for (double r : cfg.rates)
            if (std::fabs(r - sampleRate) < 0.5) return true;
        return false;
    }
    void switchOnce(int half) {
        if (cfg.useTimeInfo) {
            AsioTime timeInfo{};
            callbacks->bufferSwitchTimeInfo(&timeInfo, half, kAsioTrue);
        } else {
            callbacks->bufferSwitch(half, kAsioTrue);
        }
    }
    void runLoop() {
        const AllocCounts h0 = threadAllocCounts();
        int half = 0;
        while (!stopRunner.load(std::memory_order_relaxed)) {
            switchOnce(half);
            half ^= 1;
            runnerSwitches.fetch_add(1, std::memory_order_relaxed);
        }
        const AllocCounts h1 = threadAllocCounts();
        runnerAllocs.store(h1.allocs - h0.allocs);
        runnerFrees.store(h1.frees - h0.frees);
    }
    void joinRunner() {
        stopRunner.store(true);
        if (runner.joinable()) runner.join();
    }

    std::thread       runner;
    std::atomic<bool> stopRunner{false};
};

AsioDriverInstance instanceOf(FakeAsioDriver& fake) {
    AsioDriverInstance instance;
    instance.driver = &fake;
    return instance;
}

// The calls that matter for ordering, consecutive repeats folded together.
std::string keyOrder(const std::vector<std::string>& log) {
    static const char* const kKeys[] = {
        "init", "getChannels", "getBufferSize", "canSampleRate", "setSampleRate",
        "createBuffers", "getLatencies", "start", "stop", "disposeBuffers", "Release"};
    std::string out, last;
    for (const std::string& entry : log) {
        if (std::find(std::begin(kKeys), std::end(kKeys), entry) == std::end(kKeys)) continue;
        if (entry == last) continue;
        if (!out.empty()) out += ">";
        out += entry;
        last = entry;
    }
    return out;
}

int countOf(const std::vector<std::string>& log, const char* name) {
    return static_cast<int>(std::count(log.begin(), log.end(), std::string(name)));
}

// ---------------------------------------------------------------------------
// A stand-in engine with a known output and a record of its input.
// ---------------------------------------------------------------------------

struct TestEngine {
    std::vector<float> pattern;                    // interleaved stereo, repeated
    std::vector<float> lastIn = std::vector<float>(8192, 0.0f);
    std::size_t lastFrames = 0;
    std::size_t inCh       = 0;
    bool        inWasNull  = true;
    std::atomic<std::uint64_t> calls{0};

    static void render(void* user, const float* in, float* out, std::size_t frames) noexcept {
        auto& e = *static_cast<TestEngine*>(user);
        e.inWasNull  = (in == nullptr);
        e.lastFrames = frames;
        if (in) {
            const std::size_t n = std::min(e.lastIn.size(), frames * e.inCh);
            std::copy(in, in + n, e.lastIn.begin());
        }
        for (std::size_t i = 0; i < frames * 2; ++i)
            out[i] = e.pattern.empty() ? 0.0f : e.pattern[i % e.pattern.size()];
        e.calls.fetch_add(1, std::memory_order_relaxed);
    }
};

// --- Reading and writing native samples, written independently of the host's
// --- converter so the gates do not check the converter against itself.

std::int64_t readCode(const std::vector<unsigned char>& buf, AsioSampleType type,
                      std::size_t i) {
    const unsigned char* p = buf.data();
    if (type == kAsioSampleInt16LSB) {
        const auto u = static_cast<std::uint16_t>(p[2 * i] | (p[2 * i + 1] << 8));
        return u >= 0x8000u ? static_cast<std::int64_t>(u) - 0x10000 : u;
    }
    if (type == kAsioSampleInt24LSB) {
        const std::uint32_t u = static_cast<std::uint32_t>(p[3 * i]) |
                                (static_cast<std::uint32_t>(p[3 * i + 1]) << 8) |
                                (static_cast<std::uint32_t>(p[3 * i + 2]) << 16);
        return u >= 0x800000u ? static_cast<std::int64_t>(u) - 0x1000000 : u;
    }
    const std::uint32_t u = static_cast<std::uint32_t>(p[4 * i]) |
                            (static_cast<std::uint32_t>(p[4 * i + 1]) << 8) |
                            (static_cast<std::uint32_t>(p[4 * i + 2]) << 16) |
                            (static_cast<std::uint32_t>(p[4 * i + 3]) << 24);
    return u >= 0x80000000u ? static_cast<std::int64_t>(u) - 0x100000000LL : u;
}

void writeCode(std::vector<unsigned char>& buf, AsioSampleType type, std::size_t i,
               std::int64_t code) {
    const auto u = static_cast<std::uint64_t>(code);
    const std::size_t bytes = type == kAsioSampleInt16LSB ? 2
                            : type == kAsioSampleInt24LSB ? 3 : 4;
    for (std::size_t b = 0; b < bytes; ++b)
        buf[bytes * i + b] = static_cast<unsigned char>((u >> (8 * b)) & 0xffu);
}

double readFloating(const std::vector<unsigned char>& buf, AsioSampleType type, std::size_t i) {
    if (type == kAsioSampleFloat32LSB) {
        float v = 0.0f;
        std::memcpy(&v, buf.data() + 4 * i, 4);
        return static_cast<double>(v);
    }
    double v = 0.0;
    std::memcpy(&v, buf.data() + 8 * i, 8);
    return v;
}

void writeFloating(std::vector<unsigned char>& buf, AsioSampleType type, std::size_t i,
                   double value) {
    if (type == kAsioSampleFloat32LSB) {
        const auto v = static_cast<float>(value);
        std::memcpy(buf.data() + 4 * i, &v, 4);
    } else {
        std::memcpy(buf.data() + 8 * i, &value, 8);
    }
}

bool isFloatType(AsioSampleType t) {
    return t == kAsioSampleFloat32LSB || t == kAsioSampleFloat64LSB;
}

FakeConfig eightFrameConfig(AsioSampleType type) {
    FakeConfig c;
    c.type   = type;
    c.bufMin = c.bufMax = c.bufPref = 8;
    c.bufGran = 0;
    return c;
}

// ---------------------------------------------------------------------------
// Gates
// ---------------------------------------------------------------------------

void gate_AbiLayout() {
    check(sizeof(AsioChannelInfo) == 52 && sizeof(AsioClockSource) == 48 &&
          sizeof(AsioTimeInfo) == 48 && sizeof(AsioTimeCode) == 84 &&
          sizeof(AsioTime) == 148 && sizeof(AsioBufferInfo) == 8 + 2 * sizeof(void*) &&
          sizeof(AsioCallbacks) == 4 * sizeof(void*) && sizeof(AsioGuid) == 16,
          "ASIO ABI: struct sizes match the driver interface (4-byte packing)",
          "channelInfo=" + std::to_string(sizeof(AsioChannelInfo)) +
          " clockSource=" + std::to_string(sizeof(AsioClockSource)) +
          " timeInfo=" + std::to_string(sizeof(AsioTimeInfo)) +
          " timeCode=" + std::to_string(sizeof(AsioTimeCode)) +
          " time=" + std::to_string(sizeof(AsioTime)) +
          " bufferInfo=" + std::to_string(sizeof(AsioBufferInfo)) +
          " callbacks=" + std::to_string(sizeof(AsioCallbacks)));

    check(offsetof(AsioChannelInfo, type) == 16 && offsetof(AsioChannelInfo, name) == 20 &&
          offsetof(AsioBufferInfo, channelNum) == 4 && offsetof(AsioBufferInfo, buffers) == 8 &&
          offsetof(AsioTime, timeInfo) == 16 && offsetof(AsioTime, timeCode) == 64 &&
          offsetof(AsioTimeInfo, sampleRate) == 24 && offsetof(AsioTimeInfo, flags) == 32 &&
          offsetof(AsioTimeCode, flags) == 16 && offsetof(AsioTimeCode, future) == 20,
          "ASIO ABI: field offsets match the driver interface",
          "channelInfo.type@" + std::to_string(offsetof(AsioChannelInfo, type)) +
          " bufferInfo.buffers@" + std::to_string(offsetof(AsioBufferInfo, buffers)) +
          " time.timeCode@" + std::to_string(offsetof(AsioTime, timeCode)));

    check(kAsioSampleInt16LSB == 16 && kAsioSampleInt24LSB == 17 && kAsioSampleInt32LSB == 18 &&
          kAsioSampleFloat32LSB == 19 && kAsioSampleFloat64LSB == 20 &&
          kAsioSampleInt32LSB16 == 24 && kAsioSampleInt32LSB18 == 25 &&
          kAsioSampleInt32LSB20 == 26 && kAsioSampleInt32LSB24 == 27 &&
          kAsioSelectorSupported == 1 && kAsioEngineVersion == 2 && kAsioResetRequest == 3 &&
          kAsioBufferSizeChange == 4 && kAsioResyncRequest == 5 &&
          kAsioLatenciesChanged == 6 && kAsioSupportsTimeInfo == 7 &&
          kAsioSupportsTimeCode == 8 && kAsioOverload == 15 &&
          kAsioErrNotPresent == -1000 && kAsioErrNoMemory == -994,
          "ASIO ABI: sample-type, message and error numbers are the driver's");

    // Prove the vtable slot order by calling raw slots of a driver object
    // the way a COM client's machine code does, and seeing which method ran.
    if constexpr (sizeof(void*) == 8) {
        FakeAsioDriver fake{FakeConfig{}};
        AsioDriver* driver = &fake;
        void** vtable = *reinterpret_cast<void***>(driver);
        using NoArgFn = AsioError (*)(void*);
        using InitFn  = AsioBool (*)(void*, void*);
        int marker = 0;

        const AsioBool initOk =
            reinterpret_cast<InitFn>(vtable[kAsioVtableSlotInit])(driver, &marker);
        const bool slot3 = initOk == kAsioTrue && fake.sysHandleSeen == &marker &&
                           fake.log.back() == "init";
        reinterpret_cast<NoArgFn>(vtable[kAsioVtableSlotStart])(driver);
        const bool slot7 = fake.log.back() == "start";
        reinterpret_cast<NoArgFn>(vtable[8])(driver);
        const bool slot8 = fake.log.back() == "stop";
        reinterpret_cast<NoArgFn>(vtable[20])(driver);
        const bool slot20 = fake.log.back() == "disposeBuffers";
        reinterpret_cast<NoArgFn>(vtable[21])(driver);
        const bool slot21 = fake.controlPanelCalls.load() == 1;
        const AsioError ready =
            reinterpret_cast<NoArgFn>(vtable[kAsioVtableSlotOutputReady])(driver);
        const bool slot23 = ready == kAsioOk && fake.outputReadyCalls.load() == 1;
        using ReleaseFn = std::uint32_t (*)(void*);
        const std::uint32_t left = reinterpret_cast<ReleaseFn>(vtable[2])(driver);
        const bool slot2 = left == 0 && fake.released;

        check(slot2 && slot3 && slot7 && slot8 && slot20 && slot21 && slot23 &&
              kAsioVtableSlotCreateBuffers == 19 && kAsioVtableSlotCount == 24,
              "ASIO ABI: vtable slots 2/3/7/8/20/21/23 are Release/init/start/stop/"
              "disposeBuffers/controlPanel/outputReady",
              std::string("release=") + (slot2 ? "ok" : "WRONG") +
              " init=" + (slot3 ? "ok" : "WRONG") + " start=" + (slot7 ? "ok" : "WRONG") +
              " stop=" + (slot8 ? "ok" : "WRONG") + " dispose=" + (slot20 ? "ok" : "WRONG") +
              " panel=" + (slot21 ? "ok" : "WRONG") + " outputReady=" + (slot23 ? "ok" : "WRONG"));
    }
}

void gate_OpenCloseOrder() {
    // Driver already at the engine's rate.
    {
        FakeAsioDriver fake{FakeConfig{}};
        TestEngine engine;
        AsioDevice device;
        AsioOpenParams params;
        int windowMarker = 0;
        params.sysHandle = &windowMarker;
        const bool opened  = device.open(instanceOf(fake), params, &TestEngine::render, &engine);
        const bool started = opened && device.start();
        const std::string openOrder = keyOrder(fake.log);
        check(opened && started &&
              openOrder == "init>getChannels>getBufferSize>canSampleRate>createBuffers>"
                           "getLatencies>start",
              "ASIO open: init, channels, buffer size, sample rate, buffers, latencies, start "
              "-- in that order", openOrder + (opened ? "" : "  error: " + device.lastError()));
        check(fake.sysHandleSeen == &windowMarker && fake.hostEngineVersion == 2 &&
              fake.hostSupportsTimeInfo == 1 && device.info().driverName == "Fake F-5A ASIO" &&
              device.info().driverVersion == 7,
              "ASIO open: driver gets the window handle, host answers engine version 2",
              "engineVersion=" + std::to_string(fake.hostEngineVersion) +
              " name=" + device.info().driverName);
        check(device.isOpen() && device.isRunning() && AsioDevice::anyDeviceActive() &&
              fake.buffersAllocated && fake.createdFrames == 256 &&
              device.info().bufferFrames == 256 && device.info().bufferMin == 64 &&
              device.info().bufferMax == 4096 && device.info().bufferGranularity == -1 &&
              device.info().numInputs == 2 && device.info().numOutputs == 2 &&
              device.info().supportedSampleRates == std::vector<double>({44100.0, 48000.0}),
              "ASIO open: preferred buffer size used, sizes/channels/sample rates reported",
              "frames=" + std::to_string(fake.createdFrames) +
              " rates=" + std::to_string(device.info().supportedSampleRates.size()));

        const std::size_t before = fake.log.size();
        device.close();
        const std::string closeOrder =
            keyOrder(std::vector<std::string>(fake.log.begin() + static_cast<std::ptrdiff_t>(before),
                                              fake.log.end()));
        check(closeOrder == "stop>disposeBuffers>Release" && fake.released &&
              !fake.buffersAllocated && fake.refs == 0 && !device.isOpen() &&
              !AsioDevice::anyDeviceActive(),
              "ASIO close: stop, dispose buffers, release -- in that order, nothing left",
              closeOrder + " refs=" + std::to_string(fake.refs));
        device.close();   // a second close must be harmless
        check(countOf(fake.log, "Release") == 1 && countOf(fake.log, "disposeBuffers") == 1 &&
              countOf(fake.log, "stop") == 1,
              "ASIO close: closing twice releases the driver only once");
    }

    // Driver at 44.1 kHz, engine at 48 kHz: the host switches the driver.
    {
        FakeConfig cfg;
        cfg.rate = 44100.0;
        FakeAsioDriver fake{cfg};
        TestEngine engine;
        AsioDevice device;
        const bool ok = device.open(instanceOf(fake), AsioOpenParams{}, &TestEngine::render,
                                    &engine) && device.start();
        const std::string order = keyOrder(fake.log);
        check(ok && fake.cfg.rate == 48000.0 && device.info().sampleRate == 48000.0 &&
              order == "init>getChannels>getBufferSize>canSampleRate>setSampleRate>"
                       "getBufferSize>createBuffers>getLatencies>start" &&
              device.info().note.find("44100") != std::string::npos,
              "ASIO open: a driver at 44100 Hz is switched to the engine's 48000 Hz first",
              order + "  note: " + device.info().note);
    }
}

void gate_OpenFailures() {
    // createBuffers fails.
    {
        FakeConfig cfg;
        cfg.failCreate = true;
        FakeAsioDriver fake{cfg};
        TestEngine engine;
        AsioDevice device;
        const bool opened = device.open(instanceOf(fake), AsioOpenParams{},
                                        &TestEngine::render, &engine);
        const std::string order = keyOrder(fake.log);
        check(!opened && order == "init>getChannels>getBufferSize>canSampleRate>"
                                  "createBuffers>Release" &&
              fake.released && !fake.buffersAllocated && !device.isOpen() &&
              !AsioDevice::anyDeviceActive() &&
              device.lastError().find("buffers") != std::string::npos &&
              device.lastError().find("fake hardware says no") != std::string::npos,
              "ASIO open: when the driver cannot create buffers it is released, never "
              "started, and the error says why", order + "  error: " + device.lastError());
        check(!device.start() && countOf(fake.log, "start") == 0,
              "ASIO open: a device that failed to open cannot be started");

        // The callbacks are free again: another driver opens fine.
        FakeAsioDriver good{FakeConfig{}};
        const bool second = device.open(instanceOf(good), AsioOpenParams{},
                                        &TestEngine::render, &engine);
        check(second && good.buffersAllocated,
              "ASIO open: after a failed open the next driver opens normally",
              device.lastError());
        device.close();   // before `good` goes out of scope
    }

    // init fails.
    {
        FakeConfig cfg;
        cfg.failInit = true;
        FakeAsioDriver fake{cfg};
        TestEngine engine;
        AsioDevice device;
        const bool opened = device.open(instanceOf(fake), AsioOpenParams{},
                                        &TestEngine::render, &engine);
        check(!opened && keyOrder(fake.log) == "init>Release" && fake.released &&
              !device.lastError().empty(),
              "ASIO open: a driver whose hardware does not start is released right away",
              keyOrder(fake.log) + "  error: " + device.lastError());
    }

    // The engine's sample rate is not available.
    {
        FakeAsioDriver fake{FakeConfig{}};   // offers 44100 and 48000 only
        TestEngine engine;
        AsioDevice device;
        AsioOpenParams params;
        params.sampleRate = 96000.0;
        const bool opened = device.open(instanceOf(fake), params, &TestEngine::render, &engine);
        check(!opened && countOf(fake.log, "createBuffers") == 0 &&
              countOf(fake.log, "setSampleRate") == 0 && !fake.buffersAllocated &&
              fake.released && !AsioDevice::anyDeviceActive() &&
              device.lastError().find("96000 Hz") != std::string::npos &&
              device.lastError().find("48000 Hz") != std::string::npos,
              "ASIO open: an unsupported sample rate fails with a clear message and "
              "allocates no buffers", keyOrder(fake.log) + "  error: " + device.lastError());
    }

    // A channel that does not exist.
    {
        FakeAsioDriver fake{FakeConfig{}};
        TestEngine engine;
        AsioDevice device;
        AsioOpenParams params;
        params.outputChannelOffset = 2;   // the driver has outputs 1 and 2 only
        const bool opened = device.open(instanceOf(fake), params, &TestEngine::render, &engine);
        check(!opened && fake.released && countOf(fake.log, "createBuffers") == 0 &&
              device.lastError().find("output 3 does not exist") != std::string::npos,
              "ASIO open: asking for an output channel the driver does not have fails "
              "cleanly", device.lastError());
    }

    // Only one device at a time.
    {
        FakeAsioDriver first{FakeConfig{}}, second{FakeConfig{}};
        TestEngine engine;
        engine.pattern = {0.5f, -0.5f};
        AsioDevice a, b;
        const bool aOk = a.open(instanceOf(first), AsioOpenParams{}, &TestEngine::render, &engine)
                         && a.start();
        const bool bOk = b.open(instanceOf(second), AsioOpenParams{}, &TestEngine::render, &engine);
        first.pump(4);
        check(aOk && !bOk && second.released && countOf(second.log, "init") == 0 &&
              b.lastError().find("Only one ASIO driver") != std::string::npos &&
              engine.calls.load() == 4 &&
              readCode(first.outs[0].half[1], kAsioSampleInt32LSB, 0) == 1073741824,
              "ASIO open: a second device is refused while one is open, and the first "
              "keeps playing", b.lastError());
    }
}

struct TypeCase {
    AsioSampleType type;
    const char*    label;
    std::int64_t   fullScale;   // 2^(bits-1); 0 for float formats
};

void gate_SampleFormats() {
    const TypeCase cases[] = {
        {kAsioSampleInt16LSB,   "16-bit",            32768},
        {kAsioSampleInt24LSB,   "24-bit packed",     8388608},
        {kAsioSampleInt32LSB,   "32-bit",            2147483648LL},
        {kAsioSampleFloat32LSB, "32-bit float",      0},
        {kAsioSampleFloat64LSB, "64-bit float",      0},
        {kAsioSampleInt32LSB16, "16-bit in 32-bit",  32768},
        {kAsioSampleInt32LSB18, "18-bit in 32-bit",  131072},
        {kAsioSampleInt32LSB20, "20-bit in 32-bit",  524288},
        {kAsioSampleInt32LSB24, "24-bit in 32-bit",  8388608},
    };

    // What the engine plays: full scale, zero, negative full scale, halves,
    // and values beyond +/-1.0 that must clip.
    const float left[8]  = {1.0f, 0.0f, -1.0f, 0.5f, -0.5f, 1.5f, -1.5f, 0.25f};
    const float right[8] = {0.25f, -0.25f, 2.0f, -2.0f, 1.0f, -1.0f, 0.0f, 0.75f};

    for (const TypeCase& tc : cases) {
        FakeAsioDriver fake{eightFrameConfig(tc.type)};
        TestEngine engine;
        AsioDevice device;
        const bool ok = device.open(instanceOf(fake), AsioOpenParams{}, &TestEngine::render,
                                    &engine) && device.start();
        if (!ok) {
            check(false, "ASIO sample format: device opens", std::string(tc.label) + ": " +
                                                             device.lastError());
            continue;
        }
        engine.inCh = static_cast<std::size_t>(device.info().inputChannels);
        const std::int64_t fs = tc.fullScale;
        const bool isFloat = isFloatType(tc.type);

        // Expected driver codes, written out from the scaling rule.
        const std::int64_t wantL[8] = {fs - 1, 0, -fs, fs / 2, -fs / 2, fs - 1, -fs, fs / 4};
        const std::int64_t wantR[8] = {fs / 4, -fs / 4, fs - 1, -fs, fs - 1, -fs, 0, 3 * fs / 4};
        const double wantLf[8] = {1.0, 0.0, -1.0, 0.5, -0.5, 1.0, -1.0, 0.25};
        const double wantRf[8] = {0.25, -0.25, 1.0, -1.0, 1.0, -1.0, 0.0, 0.75};

        // What the driver records.
        const std::int64_t inA[8] = {fs - 1, 0, -fs, fs / 2, -fs / 2, 1, -1, fs / 4};
        const std::int64_t inB[8] = {-fs, fs - 1, 0, -1, 1, fs / 4, fs / 2, -fs / 2};
        const double inAf[8] = {1.0, 0.0, -1.0, 0.5, -0.5, 1.5, -0.125, 0.25};
        const double inBf[8] = {0.25, -0.125, 1.5, -0.5, 0.5, -1.0, 0.0, 1.0};

        int  outMismatches = 0, inMismatches = 0, wrongHalf = 0;
        std::string firstBad;
        const AllocCounts heap = fake.pump(2,
            [&](int k, int half) {
                // On the second switch the engine swaps left and right, so
                // each half must carry fresh data.
                engine.pattern.clear();
                for (int i = 0; i < 8; ++i) {
                    engine.pattern.push_back(k == 0 ? left[i] : right[i]);
                    engine.pattern.push_back(k == 0 ? right[i] : left[i]);
                }
                fake.fillOutputs(0x5A);
                for (std::size_t i = 0; i < 8; ++i) {
                    const std::size_t h = static_cast<std::size_t>(half);
                    if (isFloat) {
                        writeFloating(fake.ins[0].half[h], tc.type, i, k == 0 ? inAf[i] : inBf[i]);
                        writeFloating(fake.ins[1].half[h], tc.type, i, k == 0 ? inBf[i] : inAf[i]);
                    } else {
                        writeCode(fake.ins[0].half[h], tc.type, i, k == 0 ? inA[i] : inB[i]);
                        writeCode(fake.ins[1].half[h], tc.type, i, k == 0 ? inB[i] : inA[i]);
                    }
                }
            },
            [&](int k, int half) {
                const std::size_t h = static_cast<std::size_t>(half);
                for (std::size_t i = 0; i < 8; ++i) {
                    if (isFloat) {
                        const double gotL = readFloating(fake.outs[0].half[h], tc.type, i);
                        const double gotR = readFloating(fake.outs[1].half[h], tc.type, i);
                        const double expL = k == 0 ? wantLf[i] : wantRf[i];
                        const double expR = k == 0 ? wantRf[i] : wantLf[i];
                        if (gotL != expL || gotR != expR) {
                            if (outMismatches++ == 0)
                                firstBad = "frame " + std::to_string(i) + " got " +
                                           std::to_string(gotL) + "/" + std::to_string(gotR);
                        }
                        const float eA = static_cast<float>(k == 0 ? inAf[i] : inBf[i]);
                        const float eB = static_cast<float>(k == 0 ? inBf[i] : inAf[i]);
                        if (engine.lastIn[2 * i] != eA || engine.lastIn[2 * i + 1] != eB)
                            ++inMismatches;
                    } else {
                        const std::int64_t gotL = readCode(fake.outs[0].half[h], tc.type, i);
                        const std::int64_t gotR = readCode(fake.outs[1].half[h], tc.type, i);
                        const std::int64_t expL = k == 0 ? wantL[i] : wantR[i];
                        const std::int64_t expR = k == 0 ? wantR[i] : wantL[i];
                        if (gotL != expL || gotR != expR) {
                            if (outMismatches++ == 0)
                                firstBad = "frame " + std::to_string(i) + " got " +
                                           std::to_string(gotL) + "/" + std::to_string(gotR) +
                                           " want " + std::to_string(expL) + "/" +
                                           std::to_string(expR);
                        }
                        const std::int64_t cA = k == 0 ? inA[i] : inB[i];
                        const std::int64_t cB = k == 0 ? inB[i] : inA[i];
                        const float eA = static_cast<float>(static_cast<double>(cA) /
                                                            static_cast<double>(fs));
                        const float eB = static_cast<float>(static_cast<double>(cB) /
                                                            static_cast<double>(fs));
                        if (engine.lastIn[2 * i] != eA || engine.lastIn[2 * i + 1] != eB)
                            ++inMismatches;
                    }
                }
                // The other half of the double buffer must not be touched.
                if (!fake.halfIsAll(fake.outs[0], half ^ 1, 0x5A) ||
                    !fake.halfIsAll(fake.outs[1], half ^ 1, 0x5A))
                    ++wrongHalf;
            });
        // heap activity inside the hooks belongs to the test, not the host
        (void)heap;

        check(outMismatches == 0,
              (std::string("ASIO output, ") + tc.label +
               ": full scale, zero, negative and clipped values arrive as the exact codes").c_str(),
              outMismatches == 0
                  ? (isFloat ? std::string("+1.0 -> 1.0, +1.5 -> 1.0 (clipped), -1.5 -> -1.0")
                             : "+1.0 -> " + std::to_string(fs - 1) + ", -1.0 -> " +
                               std::to_string(-fs) + ", 0.5 -> " + std::to_string(fs / 2))
                  : std::to_string(outMismatches) + " wrong; first: " + firstBad);
        check(inMismatches == 0 && !engine.inWasNull && engine.lastFrames == 8,
              (std::string("ASIO input, ") + tc.label +
               ": driver samples reach the engine as the exact floats").c_str(),
              std::to_string(inMismatches) + " wrong of 32");
        check(wrongHalf == 0,
              (std::string("ASIO double buffer, ") + tc.label +
               ": only the half named by the driver is written").c_str(),
              std::to_string(wrongHalf) + " switches touched the other half");
    }

    // Raw bytes of packed 24-bit, so the byte order itself is pinned down.
    {
        float src[4] = {1.0f, -1.0f, 0.5f, -0.5f};
        unsigned char bytes[12] = {};
        asioFromFloat(kAsioSampleInt24LSB, src, 1, bytes, 4);
        const unsigned char want[12] = {0xFF, 0xFF, 0x7F,  0x00, 0x00, 0x80,
                                        0x00, 0x00, 0x40,  0x00, 0x00, 0xC0};
        check(std::memcmp(bytes, want, 12) == 0,
              "ASIO 24-bit packed: bytes are little-endian (FF FF 7F for +full scale, "
              "00 00 80 for -full scale)");

        // Every 16-bit code survives driver -> engine -> driver unchanged.
        int broken = 0;
        for (int code = -32768; code <= 32767; ++code) {
            const auto v = static_cast<std::int16_t>(code);
            float f = 0.0f;
            asioToFloat(kAsioSampleInt16LSB, &v, &f, 1, 1);
            std::int16_t back = 0;
            asioFromFloat(kAsioSampleInt16LSB, &f, 1, &back, 1);
            if (back != v) ++broken;
        }
        float nan = std::nanf("");
        std::int32_t fromNan = 12345;
        asioFromFloat(kAsioSampleInt32LSB, &nan, 1, &fromNan, 1);
        check(broken == 0 && fromNan == 0,
              "ASIO conversion: all 65536 16-bit codes round-trip exactly; NaN becomes silence",
              std::to_string(broken) + " codes changed");

        check(asioBytesPerSample(kAsioSampleInt16LSB) == 2 &&
              asioBytesPerSample(kAsioSampleInt24LSB) == 3 &&
              asioBytesPerSample(kAsioSampleInt32LSB) == 4 &&
              asioBytesPerSample(kAsioSampleFloat32LSB) == 4 &&
              asioBytesPerSample(kAsioSampleFloat64LSB) == 8 &&
              asioBytesPerSample(kAsioSampleInt32MSB) == 0 &&
              asioBytesPerSample(kAsioSampleDsdInt8LSB1) == 0,
              "ASIO conversion: sample sizes are 2/3/4/4/8 bytes; big-endian and DSD are "
              "reported as unsupported");
    }

    // A driver with a format this host does not handle is refused, not guessed at.
    {
        FakeAsioDriver fake{eightFrameConfig(kAsioSampleInt32MSB)};
        TestEngine engine;
        AsioDevice device;
        const bool opened = device.open(instanceOf(fake), AsioOpenParams{},
                                        &TestEngine::render, &engine);
        check(!opened && fake.released && countOf(fake.log, "createBuffers") == 0 &&
              device.lastError().find("big-endian") != std::string::npos,
              "ASIO open: a big-endian driver format is refused with a clear message",
              device.lastError());
    }
}

void gate_ChannelRouting() {
    // 6 inputs, 8 outputs: record from inputs 4+5, play on outputs 5+6.
    {
        FakeConfig cfg = eightFrameConfig(kAsioSampleInt32LSB);
        cfg.numIn  = 6;
        cfg.numOut = 8;
        FakeAsioDriver fake{cfg};
        TestEngine engine;
        for (int i = 0; i < 8; ++i) {
            engine.pattern.push_back(0.5f);
            engine.pattern.push_back(-0.25f);
        }
        AsioDevice device;
        AsioOpenParams params;
        params.inputChannelOffset  = 3;
        params.outputChannelOffset = 4;
        const bool ok = device.open(instanceOf(fake), params, &TestEngine::render, &engine) &&
                        device.start();
        engine.inCh = static_cast<std::size_t>(device.info().inputChannels);

        int silentOk = 0, pairOk = 0, inputOk = 0;
        if (ok) {
            fake.pump(2,
                [&](int, int half) {
                    fake.fillOutputs(0x5A);
                    // Each driver input channel c carries the constant (c + 1) / 8.
                    for (std::size_t c = 3; c <= 4; ++c)
                        for (std::size_t i = 0; i < 8; ++i)
                            writeCode(fake.ins[c].half[static_cast<std::size_t>(half)],
                                      kAsioSampleInt32LSB, i,
                                      static_cast<std::int64_t>(c + 1) * 268435456LL);
                },
                [&](int, int half) {
                    const std::size_t h = static_cast<std::size_t>(half);
                    bool silent = true, pair = true, input = true;
                    for (std::size_t c = 0; c < 8; ++c) {
                        if (c == 4 || c == 5) continue;
                        if (!fake.halfIsAll(fake.outs[c], half, 0x00)) silent = false;
                    }
                    for (std::size_t i = 0; i < 8; ++i) {
                        if (readCode(fake.outs[4].half[h], kAsioSampleInt32LSB, i) != 1073741824)
                            pair = false;
                        if (readCode(fake.outs[5].half[h], kAsioSampleInt32LSB, i) != -536870912)
                            pair = false;
                        if (engine.lastIn[2 * i] != 0.5f || engine.lastIn[2 * i + 1] != 0.625f)
                            input = false;
                    }
                    silentOk += silent ? 1 : 0;
                    pairOk   += pair ? 1 : 0;
                    inputOk  += input ? 1 : 0;
                });
        }
        check(ok && fake.createdInputs == std::vector<int>({3, 4}) &&
              fake.createdOutputs == std::vector<int>({0, 1, 2, 3, 4, 5, 6, 7}) &&
              !fake.ins[0].created && !fake.ins[5].created &&
              device.info().inputChannelOffset == 3 && device.info().outputChannelOffset == 4,
              "ASIO channels: buffers are created for inputs 4+5 and all 8 outputs",
              "inputs=" + std::to_string(fake.createdInputs.size()) +
              " outputs=" + std::to_string(fake.createdOutputs.size()) +
              (ok ? "" : "  error: " + device.lastError()));
        check(pairOk == 2 && inputOk == 2,
              "ASIO channels: the mix lands on outputs 5+6 and the engine hears inputs 4+5",
              "out 5 = 1073741824 (0.5), out 6 = -536870912 (-0.25), in = 0.5 / 0.625");
        check(silentOk == 2,
              "ASIO channels: the six unused outputs are written as silence every buffer");
    }

    // One input only, taken from the last channel; last output alone -> mono mix.
    {
        FakeConfig cfg = eightFrameConfig(kAsioSampleInt16LSB);
        cfg.numIn  = 6;
        cfg.numOut = 4;
        FakeAsioDriver fake{cfg};
        TestEngine engine;
        for (int i = 0; i < 8; ++i) {
            engine.pattern.push_back(0.5f);
            engine.pattern.push_back(-0.25f);
        }
        AsioDevice device;
        AsioOpenParams params;
        params.inputChannels       = 1;
        params.inputChannelOffset  = 5;
        params.outputChannelOffset = 3;
        const bool ok = device.open(instanceOf(fake), params, &TestEngine::render, &engine) &&
                        device.start();
        engine.inCh = static_cast<std::size_t>(device.info().inputChannels);
        bool good = ok;
        if (ok) {
            fake.pump(1,
                [&](int, int half) {
                    fake.fillOutputs(0x5A);
                    for (std::size_t i = 0; i < 8; ++i)
                        writeCode(fake.ins[5].half[static_cast<std::size_t>(half)],
                                  kAsioSampleInt16LSB, i, -8192 + static_cast<std::int64_t>(i));
                },
                [&](int, int half) {
                    const std::size_t h = static_cast<std::size_t>(half);
                    for (std::size_t i = 0; i < 8; ++i) {
                        // (0.5 + -0.25) / 2 = 0.125 -> 4096
                        if (readCode(fake.outs[3].half[h], kAsioSampleInt16LSB, i) != 4096)
                            good = false;
                        const float want = static_cast<float>(-8192 + static_cast<int>(i)) / 32768.0f;
                        if (engine.lastIn[i] != want) good = false;
                    }
                    for (std::size_t c = 0; c < 3; ++c)
                        if (!fake.halfIsAll(fake.outs[c], half, 0x00)) good = false;
                });
        }
        check(good && device.info().inputChannels == 1 && device.info().outputChannels == 1 &&
              fake.createdInputs == std::vector<int>({5}) &&
              device.info().note.find("mono") != std::string::npos,
              "ASIO channels: a single input (6) and a single last output (4) work; "
              "stereo is folded to mono there",
              "out 4 = 4096 (0.125)  note: " + device.info().note);
    }

    // A driver with no inputs still plays; the engine is told there is no input.
    {
        FakeConfig cfg = eightFrameConfig(kAsioSampleFloat32LSB);
        cfg.numIn = 0;
        FakeAsioDriver fake{cfg};
        TestEngine engine;
        engine.pattern = {0.75f, -0.75f};
        AsioDevice device;
        const bool ok = device.open(instanceOf(fake), AsioOpenParams{}, &TestEngine::render,
                                    &engine) && device.start();
        if (ok) fake.pump(1);
        check(ok && device.info().inputChannels == 0 && engine.inWasNull &&
              fake.createdInputs.empty() &&
              readFloating(fake.outs[0].half[0], kAsioSampleFloat32LSB, 7) == 0.75 &&
              readFloating(fake.outs[1].half[0], kAsioSampleFloat32LSB, 7) == -0.75,
              "ASIO channels: an output-only driver plays and the engine gets no input",
              device.lastError());
    }
}

void gate_BufferSizes() {
    const auto openWith = [](FakeConfig cfg, int requested, int& created, std::string& note) {
        FakeAsioDriver fake{std::move(cfg)};
        TestEngine engine;
        AsioDevice device;
        AsioOpenParams params;
        params.bufferFrames = requested;
        const bool ok = device.open(instanceOf(fake), params, &TestEngine::render, &engine);
        created = fake.createdFrames;
        note    = device.info().note;
        return ok && device.info().bufferFrames == created;
    };
    int a = 0, b = 0, c = 0, d = 0, e = 0;
    std::string na, nb, nc, nd, ne;
    FakeConfig pow2;                       // 64..4096, powers of two, prefers 256
    FakeConfig stepped;
    stepped.bufMin = 64; stepped.bufMax = 1024; stepped.bufPref = 128; stepped.bufGran = 32;
    const bool okA = openWith(pow2, 512, a, na);
    const bool okB = openWith(pow2, 500, b, nb);
    const bool okC = openWith(stepped, 160, c, nc);
    const bool okD = openWith(stepped, 100, d, nd);
    const bool okE = openWith(pow2, 8192, e, ne);
    check(okA && okB && okC && okD && okE && a == 512 && b == 256 && c == 160 && d == 128 &&
          e == 256 && na.empty() && nc.empty() &&
          nb.find("500") != std::string::npos && nd.find("100") != std::string::npos &&
          ne.find("8192") != std::string::npos,
          "ASIO buffer size: a valid request is honoured, an invalid one falls back to the "
          "driver's preferred size and says so",
          "512->" + std::to_string(a) + " 500->" + std::to_string(b) + " 160->" +
          std::to_string(c) + " 100->" + std::to_string(d) + " 8192->" + std::to_string(e));
}

void gate_LatencyAndMessages() {
    FakeAsioDriver fake{FakeConfig{}};
    TestEngine engine;
    engine.pattern = {0.5f, 0.5f};
    AsioDevice device;
    const bool ok = device.open(instanceOf(fake), AsioOpenParams{}, &TestEngine::render, &engine)
                    && device.start();
    check(ok && device.info().inputLatencyFrames == 137 &&
          device.info().outputLatencyFrames == 291,
          "ASIO latency: the driver's input and output latency are reported in samples",
          "in=" + std::to_string(device.info().inputLatencyFrames) +
          " out=" + std::to_string(device.info().outputLatencyFrames));
    if (!ok) return;

    // What the host says it understands.
    const auto supported = [&](AsioLong selector) {
        return fake.messageFromDriverThread(kAsioSelectorSupported, selector);
    };
    check(supported(kAsioResetRequest) == 1 && supported(kAsioEngineVersion) == 1 &&
          supported(kAsioBufferSizeChange) == 1 && supported(kAsioResyncRequest) == 1 &&
          supported(kAsioLatenciesChanged) == 1 && supported(kAsioSupportsTimeInfo) == 1 &&
          supported(kAsioOverload) == 1 && supported(kAsioSupportsTimeCode) == 0 &&
          supported(kAsioSupportsInputMonitor) == 0 && supported(999) == 0 &&
          fake.messageFromDriverThread(kAsioEngineVersion, 0) == 2 &&
          fake.messageFromDriverThread(kAsioSupportsTimeCode, 0) == 0 &&
          fake.messageFromDriverThread(999, 0) == 0,
          "ASIO messages: host answers which requests it handles, engine version 2, "
          "and 0 for anything unknown");

    // Reset request in the middle of a run of buffers.
    fake.pump(5);
    const std::size_t logBefore = fake.log.size();
    const bool flagBefore = device.reopenRequested();
    AsioLong resetAnswer = -1;
    fake.pump(10, [](int, int) {},
              [&](int k, int) {
                  if (k == 4)
                      resetAnswer = fake.callbacks->asioMessage(kAsioResetRequest, 0,
                                                                nullptr, nullptr);
              });
    check(!flagBefore && resetAnswer == 1 && device.reopenRequested() &&
          fake.log.size() == logBefore && device.isOpen() && device.isRunning() &&
          fake.buffersAllocated && !fake.released && engine.calls.load() == 15 &&
          device.bufferSwitchCount() == 15,
          "ASIO reset request: sets the reopen flag; nothing is stopped or freed inside "
          "the callback and audio keeps running",
          "buffers processed=" + std::to_string(engine.calls.load()) +
          " driver calls made by host during callback=" +
          std::to_string(fake.log.size() - logBefore));
    const bool first = device.consumeReopenRequest();
    const bool again = device.consumeReopenRequest();
    check(first && !again, "ASIO reset request: the flag is reported once, then cleared");

    // Buffer size change.
    const AsioLong sizeAnswer = fake.messageFromDriverThread(kAsioBufferSizeChange, 512);
    check(sizeAnswer == 1 && device.announcedBufferFrames() == 512 &&
          device.consumeReopenRequest() && fake.createdFrames == 256 && fake.buffersAllocated,
          "ASIO buffer size change: sets the reopen flag and remembers the new size (512); "
          "the running buffers are left alone");

    // Sample rate change.
    fake.rateChangeFromDriverThread(48000.0);
    const bool sameRateFlag = device.reopenRequested();
    fake.rateChangeFromDriverThread(44100.0);
    check(!sameRateFlag && device.consumeReopenRequest(),
          "ASIO sample rate change: a different rate asks for a reopen, the same rate does not");

    // Dropout counter.
    const std::uint64_t x0 = device.xrunCount();
    fake.messageFromDriverThread(kAsioOverload, 0);
    fake.messageFromDriverThread(kAsioOverload, 0);
    fake.messageFromDriverThread(kAsioOverload, 0);
    fake.messageFromDriverThread(kAsioResyncRequest, 0);
    check(x0 == 0 && device.xrunCount() == 4 && !device.reopenRequested(),
          "ASIO dropouts: 3 overload + 1 resync messages count as 4, without a reopen",
          "count=" + std::to_string(device.xrunCount()));

    // Latency change.
    fake.cfg.inLatency  = 64;
    fake.cfg.outLatency = 96;
    const bool quietBefore = !device.consumeLatencyChange();
    const AsioLong latAnswer = fake.messageFromDriverThread(kAsioLatenciesChanged, 0);
    const bool stale = device.info().inputLatencyFrames == 137;
    const bool flagged = device.consumeLatencyChange();
    const bool reread  = device.refreshLatencies();
    check(quietBefore && latAnswer == 1 && stale && flagged && reread &&
          device.info().inputLatencyFrames == 64 && device.info().outputLatencyFrames == 96 &&
          !device.consumeLatencyChange(),
          "ASIO latency change: flagged by the driver, re-read on the control thread "
          "(137/291 -> 64/96)");

    check(device.showControlPanel() && fake.controlPanelCalls.load() == 1,
          "ASIO control panel: the driver's own settings window can be opened");
}

void gate_OutputReadyAndTimeInfo() {
    {
        FakeAsioDriver fake{FakeConfig{}};
        TestEngine engine;
        AsioDevice device;
        const bool ok = device.open(instanceOf(fake), AsioOpenParams{}, &TestEngine::render,
                                    &engine) && device.start();
        const int afterOpen = fake.outputReadyCalls.load();
        if (ok) fake.pump(100);
        check(ok && afterOpen == 1 && fake.outputReadyCalls.load() == 101 &&
              device.info().usesOutputReady,
              "ASIO outputReady: a driver that supports it is told after every buffer",
              "asked once at open, then " + std::to_string(fake.outputReadyCalls.load() - afterOpen) +
              " calls for 100 buffers");
    }
    {
        FakeConfig cfg;
        cfg.outputReadySupported = false;
        FakeAsioDriver fake{cfg};
        TestEngine engine;
        AsioDevice device;
        const bool ok = device.open(instanceOf(fake), AsioOpenParams{}, &TestEngine::render,
                                    &engine) && device.start();
        if (ok) fake.pump(100);
        check(ok && fake.outputReadyCalls.load() == 1 && !device.info().usesOutputReady &&
              engine.calls.load() == 100,
              "ASIO outputReady: a driver that does not support it is asked once at open "
              "and never called again",
              std::to_string(fake.outputReadyCalls.load() - 1) + " calls for 100 buffers");
    }
    {
        FakeConfig cfg = eightFrameConfig(kAsioSampleInt16LSB);
        cfg.useTimeInfo = true;
        FakeAsioDriver fake{cfg};
        TestEngine engine;
        engine.pattern = {0.5f, -0.5f};
        AsioDevice device;
        const bool ok = device.open(instanceOf(fake), AsioOpenParams{}, &TestEngine::render,
                                    &engine) && device.start();
        if (ok) fake.pump(3);
        check(ok && engine.calls.load() == 3 &&
              readCode(fake.outs[0].half[0], kAsioSampleInt16LSB, 3) == 16384 &&
              readCode(fake.outs[1].half[1], kAsioSampleInt16LSB, 3) == -16384,
              "ASIO time-info callback: a driver that uses bufferSwitchTimeInfo gets the "
              "same audio", "3 buffers, out = 16384 / -16384");
    }
}

void gate_RealtimeSafety() {
    // Thousands of buffers: no heap activity on the driver's thread.
    {
        FakeConfig cfg;
        cfg.numIn  = 4;
        cfg.numOut = 8;
        cfg.type   = kAsioSampleInt24LSB;
        FakeAsioDriver fake{cfg};
        TestEngine engine;
        engine.pattern = {0.3f, -0.6f, 0.9f, -0.1f};
        AsioDevice device;
        AsioOpenParams params;
        params.inputChannelOffset  = 2;
        params.outputChannelOffset = 6;
        const bool ok = device.open(instanceOf(fake), params, &TestEngine::render, &engine) &&
                        device.start();
        engine.inCh = static_cast<std::size_t>(device.info().inputChannels);
        AllocCounts heap{1, 1};
        if (ok) heap = fake.pump(5000);
        check(ok && heap.allocs == 0 && heap.frees == 0 && engine.calls.load() == 5000 &&
              device.bufferSwitchCount() == 5000,
              "ASIO callback: zero heap allocations and zero frees over 5000 buffer switches",
              "allocs=" + std::to_string(heap.allocs) + " frees=" + std::to_string(heap.frees));
    }

    // A driver thread hammering the callbacks while the device is closed,
    // including a sloppy driver that keeps calling after stop() returned.
    for (const bool rude : {false, true}) {
        int clean = 0;
        std::uint64_t switches = 0, heapOps = 0, lateCallbacks = 0;
        const int rounds = 25;
        for (int round = 0; round < rounds; ++round) {
            FakeConfig cfg;
            cfg.freeRun = true;
            cfg.rude    = rude;
            cfg.bufPref = 64;
            FakeAsioDriver fake{cfg};
            TestEngine engine;
            engine.pattern = {0.25f, -0.25f};
            // When the host disposes the buffers it has already cut the
            // callbacks off. Give the driver thread time to keep calling
            // and make sure none of those calls reaches the engine.
            std::uint64_t callsAtDispose = 0, callbacksAtDispose = 0, callbacksLater = 0;
            fake.onDispose = [&] {
                callsAtDispose     = engine.calls.load();
                callbacksAtDispose = fake.runnerSwitches.load();
                std::this_thread::sleep_for(std::chrono::milliseconds(2));
                callbacksLater     = fake.runnerSwitches.load();
            };
            AsioDevice device;
            if (!device.open(instanceOf(fake), AsioOpenParams{}, &TestEngine::render, &engine) ||
                !device.start())
                continue;
            while (engine.calls.load() < 50) std::this_thread::yield();
            device.close();
            lateCallbacks += callbacksLater - callbacksAtDispose;
            if (engine.calls.load() == callsAtDispose && fake.released &&
                !fake.buffersAllocated && !AsioDevice::anyDeviceActive())
                ++clean;
            switches += fake.runnerSwitches.load();
            heapOps  += fake.runnerAllocs.load() + fake.runnerFrees.load();
        }
        check(clean == rounds && heapOps == 0 && switches >= 50u * rounds &&
              (rude ? lateCallbacks > 0 : lateCallbacks == 0),
              rude ? "ASIO close: safe even when the driver keeps calling back after stop "
                     "(25 rounds, engine never called after close)"
                   : "ASIO close: closing under a free-running driver thread is clean "
                     "(25 rounds, engine never called after close)",
              std::to_string(switches) + " buffers, " + std::to_string(lateCallbacks) +
              " late callbacks ignored, heap ops on driver thread=" + std::to_string(heapOps));
    }
}

#if defined(HEM_HAS_MINIAUDIO)

std::shared_ptr<hem::SourceBuffer> rampSource(std::int64_t frames) {
    auto s = std::make_shared<hem::SourceBuffer>();
    s->sampleRate  = kSr;
    s->numChannels = 1;
    s->channels.assign(1, std::vector<float>(static_cast<std::size_t>(frames)));
    for (std::int64_t i = 0; i < frames; ++i)
        s->channels[0][static_cast<std::size_t>(i)] =
            0.4f * static_cast<float>(std::sin(static_cast<double>(i) * 0.05));
    return s;
}

// A full engine (timeline clip playing) behind an AudioIo.
struct EngineRig {
    hem::ui::ParamBus   bus;
    hem::ui::EngineGlue glue{static_cast<double>(kSr)};
    std::unique_ptr<AudioIo> io;

    EngineRig() {
        auto& tl = glue.timeline();
        hem::ClipPlacement pl;
        pl.timelineStartSamples = 0;
        pl.lengthSamples        = 100LL * kSr;
        pl.looped               = true;
        tl.addClipToTrack(tl.addTrack("A"), rampSource(kSr), pl);
        bus.fire(ParamId::TransportPlay);
        glue.sync(bus);
        io = std::make_unique<AudioIo>(static_cast<double>(kSr), 512, glue, bus);
    }
};

void gate_DeviceManagerAsio() {
    EngineRig rig;        // driven through DeviceManager + the fake ASIO driver
    EngineRig reference;  // the same engine, called directly

    FakeConfig cfg;
    cfg.numIn  = 4;
    cfg.numOut = 4;
    cfg.bufPref = 128;
    cfg.name = "Aveek F-5A (fake)";
    std::vector<std::unique_ptr<FakeAsioDriver>> created;

    AsioDriverProvider provider;
    provider.list = [] {
        AsioDriverEntry e;
        e.name        = "Fake F-5A ASIO";
        e.clsid       = "{00000000-0000-0000-0000-000000000001}";
        e.description = "Fake F-5A ASIO (test driver)";
        return std::vector<AsioDriverEntry>{e};
    };
    provider.create = [&](const AsioDriverEntry&, std::string&) {
        created.push_back(std::make_unique<FakeAsioDriver>(cfg));
        return instanceOf(*created.back());
    };

    DeviceManager manager(*rig.io);
    manager.setAsioProvider(provider);

    const auto outputs = manager.listOutputDevices();
    const auto inputs  = manager.listInputDevices();
    const auto isFake = [](const DeviceEntry& e) {
        return e.backend == DeviceBackend::Asio && e.id == "Fake F-5A ASIO" &&
               e.name == "Fake F-5A ASIO (test driver)" && e.supportsInput && e.supportsOutput;
    };
    const auto outIt = std::find_if(outputs.begin(), outputs.end(), isFake);
    check(outIt != outputs.end() &&
          std::find_if(inputs.begin(), inputs.end(), isFake) != inputs.end(),
          "Device list: an installed ASIO driver appears as both an output and an input device",
          std::to_string(outputs.size()) + " outputs, " + std::to_string(inputs.size()) + " inputs");
    if (outIt == outputs.end()) return;

    DeviceSpec spec = DeviceManager::specFor(*outIt);
    spec.inputChannelOffset  = 2;
    spec.outputChannelOffset = 2;
    const DeviceReport report = manager.open(spec);
    check(report.ok && manager.isOpen() && report.backendName == "ASIO" &&
          report.deviceName == "Aveek F-5A (fake)" && report.sampleRate == 48000 &&
          report.bufferFrames == 128 && report.inputChannels == 2 &&
          report.outputChannels == 2 && report.deviceInputChannels == 4 &&
          report.deviceOutputChannels == 4 && report.inputLatencyFrames == 137 &&
          report.outputLatencyFrames == 291 && report.latencyReportedByDriver &&
          manager.inputLatencyFrames() == 137 && manager.outputLatencyFrames() == 291 &&
          rig.io->inputChannels() == 2 && created.size() == 1,
          "Device manager: opening the ASIO driver reports the negotiated rate, buffer, "
          "channels and the driver's latencies",
          report.ok ? "48000 Hz, 128 samples, latency in 137 / out 291"
                    : "error: " + report.error);
    if (!report.ok) return;

    // Real engine audio through the driver, compared sample for sample with
    // the same engine called directly.
    FakeAsioDriver& fake = *created.back();
    const int kSwitches = 40;
    std::vector<float> in(128 * 2, 0.0f), out(128 * 2, 0.0f);
    int mismatches = 0;
    std::int64_t peakCode = 0;
    reference.io->setInputChannels(2);
    const AllocCounts heap = fake.pump(kSwitches,
        [&](int, int) { fake.fillOutputs(0x5A); },
        [&](int, int half) {
            reference.io->process(in.data(), out.data(), 128);
            const std::size_t h = static_cast<std::size_t>(half);
            for (std::size_t i = 0; i < 128; ++i) {
                for (std::size_t c = 0; c < 2; ++c) {
                    const double scaled = static_cast<double>(out[2 * i + c]) * 2147483648.0;
                    const auto want = static_cast<std::int64_t>(
                        std::llrint(std::clamp(scaled, -2147483648.0, 2147483647.0)));
                    const std::int64_t got =
                        readCode(fake.outs[2 + c].half[h], kAsioSampleInt32LSB, i);
                    if (got != want) ++mismatches;
                    peakCode = std::max<std::int64_t>(peakCode, got < 0 ? -got : got);
                }
            }
            if (!fake.halfIsAll(fake.outs[0], half, 0x00) ||
                !fake.halfIsAll(fake.outs[1], half, 0x00))
                ++mismatches;
        });
    (void)heap;
    check(mismatches == 0 && peakCode > 100000000 &&
          rig.io->framesWritten() == static_cast<std::uint64_t>(kSwitches) * 128,
          "Device manager: the real engine's audio reaches ASIO outputs 3+4 bit-exact, "
          "outputs 1+2 stay silent",
          std::to_string(rig.io->framesWritten()) + " frames, peak code " +
          std::to_string(peakCode) + ", mismatches " + std::to_string(mismatches));

    // Zero heap on the driver thread with the real engine rendering.
    const AllocCounts heap2 = fake.pump(3000);
    check(heap2.allocs == 0 && heap2.frees == 0,
          "Device manager: real engine through ASIO -- zero heap activity on the driver "
          "thread over 3000 buffers",
          "allocs=" + std::to_string(heap2.allocs) + " frees=" + std::to_string(heap2.frees));

    // Driver asks for a restart with a new buffer size; the UI thread reopens.
    const bool quiet = !manager.pollReopenRequest();
    fake.messageFromDriverThread(kAsioBufferSizeChange, 256);
    fake.messageFromDriverThread(kAsioOverload, 0);
    const std::uint64_t xruns = manager.xrunCount();
    const bool asked     = manager.pollReopenRequest();
    const bool askedOnce = !manager.pollReopenRequest();
    const bool stillOpen = !fake.released && fake.buffersAllocated;
    const DeviceReport again = manager.reopen();
    check(quiet && asked && askedOnce && stillOpen && xruns == 1 && again.ok &&
          created.size() == 2 && created[0]->released && !created[0]->buffersAllocated &&
          keyOrder(created[0]->log).ends_with("stop>disposeBuffers>Release") &&
          again.bufferFrames == 256 && created[1]->createdFrames == 256 &&
          created[1]->started,
          "Device manager: a driver restart request is seen by polling, and reopen() "
          "closes the old driver and opens a fresh one at the new buffer size (256)",
          again.ok ? keyOrder(created[0]->log) : "error: " + again.error);

    // Latency change is picked up.
    created[1]->cfg.inLatency = 50;
    created[1]->cfg.outLatency = 70;
    created[1]->messageFromDriverThread(kAsioLatenciesChanged, 0);
    const bool latPolled = manager.pollLatencyChange();
    check(latPolled && manager.inputLatencyFrames() == 50 && manager.outputLatencyFrames() == 70 &&
          !manager.pollLatencyChange() && manager.showAsioControlPanel(),
          "Device manager: a latency change from the driver updates the reported latency "
          "(50 / 70)");

    manager.close();
    check(!manager.isOpen() && created[1]->released && !AsioDevice::anyDeviceActive(),
          "Device manager: close releases the ASIO driver");

    // A driver that is not installed.
    DeviceSpec ghost;
    ghost.backend  = DeviceBackend::Asio;
    ghost.deviceId = "Ghost ASIO Driver";
    const DeviceReport missing = manager.open(ghost);
    check(!missing.ok && !manager.isOpen() &&
          missing.error.find("Ghost ASIO Driver") != std::string::npos &&
          missing.error.find("not installed") != std::string::npos,
          "Device manager: opening an ASIO driver that is not installed fails with its name "
          "in the message", missing.error);

    // The engine rate is fixed: a spec at another rate is refused up front.
    DeviceSpec wrongRate = spec;
    wrongRate.sampleRate = 44100;
    const DeviceReport refused = manager.open(wrongRate);
    check(!refused.ok && created.size() == 2 &&
          refused.error.find("48000") != std::string::npos &&
          refused.error.find("44100") != std::string::npos,
          "Device manager: a device spec at a different sample rate than the engine is "
          "refused with both rates in the message", refused.error);
}

// Opens `spec`, lets the device run, closes it, and returns the frames the
// engine rendered meanwhile (read only after the device thread is gone).
std::uint64_t framesRenderedBy(DeviceManager& manager, AudioIo& io, const DeviceSpec& spec,
                               DeviceReport& report) {
    const std::uint64_t before = io.framesWritten();
    std::uint64_t rendered = 0;
    for (int attempt = 0; attempt < 10 && rendered == 0; ++attempt) {
        report = manager.open(spec);
        if (!report.ok) return 0;
        std::this_thread::sleep_for(std::chrono::milliseconds(150 * (attempt + 1)));
        manager.close();
        rendered = io.framesWritten() - before;
    }
    return rendered;
}

void gate_DeviceManagerSystem() {
    EngineRig rig;
    DeviceManager manager(*rig.io);

    // Listing.
    const auto outputs = manager.listOutputDevices();
    const auto inputs  = manager.listInputDevices();
    const bool nullLast = !outputs.empty() && outputs.back().backend == DeviceBackend::Null &&
                          !inputs.empty() && inputs.back().backend == DeviceBackend::Null;
    bool wellFormed = true;
    for (const auto& e : outputs)
        if (e.name.empty() || !e.supportsOutput) wellFormed = false;
    for (const auto& e : inputs)
        if (e.name.empty() || !e.supportsInput) wellFormed = false;
#ifndef _WIN32
    const bool asioListOk = listSystemAsioDrivers().empty();
#else
    const bool asioListOk = true;   // whatever is installed; must simply not crash
    (void)listSystemAsioDrivers();
#endif
    check(nullLast && wellFormed && asioListOk,
          "Device list: enumeration works and always ends with the silent null device",
          std::to_string(outputs.size()) + " output(s), " + std::to_string(inputs.size()) +
          " input(s)");

    // The null device really runs the engine.
    DeviceReport report;
    const std::uint64_t rendered =
        framesRenderedBy(manager, *rig.io, DeviceManager::nullSpec(), report);
    check(report.ok && report.backendName == "Null" && report.sampleRate == 48000 &&
          report.outputChannels == 2 && report.bufferFrames > 0 &&
          report.outputLatencyFrames > 0 && !report.latencyReportedByDriver &&
          rendered > 0 && !manager.isOpen(),
          "Device manager: the null device opens, calls the engine and renders frames",
          report.ok ? std::to_string(rendered) + " frames rendered, buffer " +
                      std::to_string(report.bufferFrames)
                    : "error: " + report.error);
    const std::uint64_t afterClose = rig.io->framesWritten();
    std::this_thread::sleep_for(std::chrono::milliseconds(60));
    check(rig.io->framesWritten() == afterClose,
          "Device manager: after close the engine is no longer called");

    // Settings file round trip.
    const std::filesystem::path folder =
        std::filesystem::temp_directory_path() / "hem_gates_audio_device";
    std::error_code ec;
    std::filesystem::remove_all(folder, ec);

    DeviceSpec none;
    std::string err;
    const bool missingLoad = !DeviceManager::loadSpec(folder, none, err) && !err.empty();

    DeviceSpec saved;
    saved.backend             = DeviceBackend::Asio;
    saved.deviceId            = "Aveek F-5A ASIO";
    saved.deviceName          = "Aveek \"F-5A\" \\ mixer \xC3\xA9\t(USB)";
    saved.inputDeviceId       = "{0.0.1.00000000}.{a1b2c3d4-0000-1111-2222-333344445555}";
    saved.inputDeviceName     = "Line In\n(2)";
    saved.shareMode           = DeviceShareMode::Exclusive;
    saved.sampleRate          = 48000;
    saved.bufferFrames        = 256;
    saved.inputChannels       = 1;
    saved.inputChannelOffset  = 3;
    saved.outputChannelOffset = 6;
    std::string saveErr;
    const bool savedOk = DeviceManager::saveSpec(folder, saved, saveErr);
    DeviceSpec loaded;
    std::string loadErr;
    const bool loadedOk = DeviceManager::loadSpec(folder, loaded, loadErr);
    check(missingLoad && savedOk && loadedOk &&
          std::filesystem::exists(folder / "audio_device.json") &&
          loaded.backend == saved.backend && loaded.deviceId == saved.deviceId &&
          loaded.deviceName == saved.deviceName && loaded.inputDeviceId == saved.inputDeviceId &&
          loaded.inputDeviceName == saved.inputDeviceName &&
          loaded.shareMode == saved.shareMode && loaded.sampleRate == 48000 &&
          loaded.bufferFrames == 256 && loaded.inputChannels == 1 &&
          loaded.inputChannelOffset == 3 && loaded.outputChannelOffset == 6,
          "Audio device settings: audio_device.json round-trips every field, including "
          "quotes, backslashes and accents in names", saveErr + loadErr);

    // Saved device no longer exists -> default device, with a clear message.
    const DeviceReport fallback = manager.openSavedOrDefault(folder);
    const bool fallbackOpen = manager.isOpen();
    manager.close();
    check(fallback.ok && fallback.usedFallback && fallbackOpen &&
          fallback.spec.backend != DeviceBackend::Asio &&
          fallback.message.find("Aveek") != std::string::npos &&
          fallback.message.find("could not be opened") != std::string::npos &&
          (fallback.message.find("instead") != std::string::npos ||
           fallback.message.find("Running silent") != std::string::npos),
          "Audio device settings: when the saved device is missing, a default device is "
          "opened and the message says what happened",
          fallback.ok ? fallback.message : "error: " + fallback.error);

    // A saved device that does exist is opened as saved.
    std::string err2;
    DeviceManager::saveSpec(folder, DeviceManager::nullSpec(), err2);
    const DeviceReport direct = manager.openSavedOrDefault(folder);
    manager.close();
    check(direct.ok && !direct.usedFallback && direct.spec.backend == DeviceBackend::Null &&
          direct.backendName == "Null",
          "Audio device settings: a saved device that exists is reopened as saved",
          direct.ok ? direct.backendName : "error: " + direct.error);

    // A damaged file is reported, not trusted.
    {
        std::ofstream out(folder / "audio_device.json", std::ios::binary | std::ios::trunc);
        out << "{ \"backend\": \"asio\", \"device_id\": ";
    }
    DeviceSpec untouched;
    untouched.deviceId = "keep me";
    std::string damagedErr;
    const bool damaged = !DeviceManager::loadSpec(folder, untouched, damagedErr);
    {
        std::ofstream out(folder / "audio_device.json", std::ios::binary | std::ios::trunc);
        out << "{ \"backend\": \"teleport\" }";
    }
    std::string unknownErr;
    const bool unknown = !DeviceManager::loadSpec(folder, untouched, unknownErr);
    check(damaged && unknown && untouched.deviceId == "keep me" &&
          damagedErr.find("damaged") != std::string::npos && !unknownErr.empty(),
          "Audio device settings: a damaged or unknown settings file is rejected and "
          "changes nothing", damagedErr);
    std::filesystem::remove_all(folder, ec);

#ifndef _WIN32
    DeviceSpec wasapi;
    wasapi.backend = DeviceBackend::Wasapi;
    const DeviceReport noWasapi = manager.open(wasapi);
    DeviceSpec realAsio;
    realAsio.backend  = DeviceBackend::Asio;
    realAsio.deviceId = "Aveek F-5A ASIO";
    const DeviceReport noAsio = manager.open(realAsio);
    check(!noWasapi.ok && noWasapi.error.find("Windows") != std::string::npos &&
          !noAsio.ok && !manager.isOpen(),
          "Device manager: on Linux, WASAPI and ASIO devices fail to open with a plain "
          "message instead of crashing", noWasapi.error + " / " + noAsio.error);
#endif
}

#endif // HEM_HAS_MINIAUDIO

} // namespace

void runAsioGates() {
    gate_AbiLayout();
    gate_OpenCloseOrder();
    gate_OpenFailures();
    gate_SampleFormats();
    gate_ChannelRouting();
    gate_BufferSizes();
    gate_LatencyAndMessages();
    gate_OutputReadyAndTimeInfo();
    gate_RealtimeSafety();
#if defined(HEM_HAS_MINIAUDIO)
    gate_DeviceManagerAsio();
    gate_DeviceManagerSystem();
#endif
}

} // namespace hem::test
