#pragma once

// ASIO host: runs the engine on one ASIO driver.
//
// The device is handed an already-created driver object (see
// AsioDriverRegistry for where real ones come from), so the same code runs
// against a real sound-card driver on Windows and against the in-process
// fake driver used by the verification gates.
//
// Threading:
//  * open / start / stop / close / refreshLatencies / showControlPanel are
//    control calls. Make them all from the one thread that created the
//    driver object (the UI thread).
//  * The driver calls back on its own real-time thread. That path does no
//    heap allocation, takes no locks and does no I/O; everything it needs
//    is allocated in open().
//  * The driver's callbacks carry no user pointer, so only one AsioDevice
//    can be open at a time in the whole process. open() refuses a second.

#include "audio/asio/AsioAbi.hpp"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace hem::audio {

// The engine render entry point as the device sees it: `in` holds
// frames * inputChannels interleaved floats (null when there are no
// inputs), `outStereo` receives 2 * frames interleaved floats.
using AudioRenderFn = void (*)(void* user, const float* in, float* outStereo,
                               std::size_t frames) noexcept;

// A live driver object. The device takes over the one COM reference the
// creator holds and gives it up with Release() when it closes. `keepAlive`
// is whatever must outlive the driver (on Windows: the COM apartment); it
// is dropped right after the Release(), on the same thread.
struct AsioDriverInstance {
    AsioDriver*           driver = nullptr;
    std::shared_ptr<void> keepAlive;
};

struct AsioOpenParams {
    double sampleRate          = 48000.0;  // the engine's fixed rate
    int    bufferFrames        = 0;        // 0 = the driver's preferred size
    int    inputChannels       = 2;        // how many inputs to record from: 0, 1 or 2
    int    inputChannelOffset  = 0;        // first driver input channel to use
    int    outputChannelOffset = 0;        // first driver output channel of the stereo pair
    void*  sysHandle           = nullptr;  // main window handle (HWND) on Windows
};

struct AsioDeviceInfo {
    std::string driverName;
    int         driverVersion = 0;

    // What the driver offers.
    int numInputs  = 0;
    int numOutputs = 0;
    int bufferMin = 0, bufferMax = 0, bufferPreferred = 0, bufferGranularity = 0;
    std::vector<double> supportedSampleRates;   // of the common rates probed

    // What was negotiated.
    double sampleRate          = 0.0;
    int    bufferFrames        = 0;
    int    inputChannels       = 0;   // inputs in use (0..2)
    int    outputChannels      = 0;   // outputs in use (1..2)
    int    inputChannelOffset  = 0;
    int    outputChannelOffset = 0;
    AsioSampleType inputSampleType  = -1;
    AsioSampleType outputSampleType = -1;
    bool   usesOutputReady     = false;

    // Reported by the driver, in sample frames.
    int inputLatencyFrames  = 0;
    int outputLatencyFrames = 0;

    // Plain-English remarks about anything that was adjusted.
    std::string note;
};

class AsioDevice {
public:
    AsioDevice();
    ~AsioDevice();

    AsioDevice(const AsioDevice&)            = delete;
    AsioDevice& operator=(const AsioDevice&) = delete;

    // Initialises the driver, negotiates sample rate, buffer size and
    // channels and creates the buffers, without starting the stream. On
    // failure everything is released again and lastError() says why.
    bool open(AsioDriverInstance instance, const AsioOpenParams& params,
              AudioRenderFn render, void* renderUser);

    // Starts / stops the driver's callbacks. The buffers stay allocated.
    bool start();
    void stop();

    // stop -> dispose buffers -> release the driver. Safe to call anytime.
    void close();

    bool isOpen() const noexcept;
    bool isRunning() const noexcept;

    const AsioDeviceInfo& info() const noexcept;
    const std::string&    lastError() const noexcept;

    // True when the driver has asked for a restart (reset request, buffer
    // size change, sample rate change). The owner polls this from the UI
    // thread and then closes and reopens the device. consume...() also
    // clears the flag.
    bool reopenRequested() const noexcept;
    bool consumeReopenRequest() noexcept;

    // Buffer size the driver announced with its buffer-size-change message
    // (0 if it never sent one). Use it as the size for the reopen.
    int announcedBufferFrames() const noexcept;

    // True once after the driver said its latencies changed; follow with
    // refreshLatencies() to re-read them into info().
    bool consumeLatencyChange() noexcept;
    bool refreshLatencies();

    // Dropouts the driver reported (overload / resync messages).
    std::uint64_t xrunCount() const noexcept;
    // Buffers processed since open.
    std::uint64_t bufferSwitchCount() const noexcept;

    // Opens the driver's own settings window (where buffer size is set on
    // most interfaces). False if the driver has none.
    bool showControlPanel();

    // True while any AsioDevice in the process owns the driver callbacks.
    static bool anyDeviceActive() noexcept;

    struct Impl;

private:
    bool fail(const std::string& message);

    std::unique_ptr<Impl> impl_;
};

} // namespace hem::audio
