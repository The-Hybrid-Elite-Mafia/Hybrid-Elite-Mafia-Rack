#pragma once

#include "audio/AudioIo.hpp"

#include <memory>
#include <string>
#include <vector>

namespace hem::audio {

// Which of miniaudio's sound systems to use.
enum class MiniaudioBackendKind {
    Auto,    // miniaudio's own priority order, ending in its silent null device
    System,  // the platform's real sound system only: WASAPI on Windows,
             // PulseAudio / ALSA / JACK on Linux, Core Audio on macOS
    Null,    // miniaudio's silent null device (no hardware; used on CI)
};

enum class MiniaudioShareMode {
    Shared,     // mix with other programs (WASAPI shared)
    Exclusive,  // take the device for this program only (WASAPI exclusive)
};

struct MiniaudioDeviceInfo {
    std::string id;         // stable text id; pass it back in MiniaudioOpenParams
    std::string name;       // what the operating system calls the device
    bool        isDefault = false;
};

struct MiniaudioDeviceList {
    std::string                      backendName;   // e.g. "WASAPI", "ALSA", "Null"
    std::vector<MiniaudioDeviceInfo> outputs;
    std::vector<MiniaudioDeviceInfo> inputs;
};

struct MiniaudioOpenParams {
    MiniaudioBackendKind kind      = MiniaudioBackendKind::Auto;
    std::string          outputId;                 // empty = the default output
    std::string          inputId;                  // empty = the default input
    MiniaudioShareMode   shareMode = MiniaudioShareMode::Shared;
    int  bufferFrames        = 0;   // 0 = the engine's block size
    int  inputChannels       = 2;   // inputs to record from: 0, 1 or 2
    int  inputChannelOffset  = 0;   // first device input channel to use
    int  outputChannelOffset = 0;   // first device output channel of the stereo pair
};

struct MiniaudioOpenInfo {
    std::string backendName;
    std::string outputName;
    std::string inputName;           // empty when running playback-only
    bool   exclusive        = false;
    double sampleRate       = 0.0;   // the rate the engine is called at
    double deviceSampleRate = 0.0;   // the rate the hardware runs at
    int    bufferFrames     = 0;     // device period, in device frames
    int    periods          = 0;
    int    inputChannels    = 0;     // inputs in use (0..2)
    int    outputChannels   = 0;     // outputs in use (1..2)
    int    deviceInputChannels  = 0;
    int    deviceOutputChannels = 0;
    // Estimated from the device buffer (period x periods), in engine
    // frames. miniaudio does not report the hardware's true latency.
    int    inputLatencyFrames  = 0;
    int    outputLatencyFrames = 0;
    std::string note;
};

// Thin wrapper around miniaudio that opens a playback (+capture) device
// (WASAPI shared or exclusive on Windows, PulseAudio/ALSA/JACK on Linux,
// Core Audio on macOS, or the silent null device) and drives
// AudioIo::process from its callback. Built only when HEM_BUILD_AUDIO_IO is
// on. ASIO drivers are not handled here (miniaudio has no ASIO backend);
// see audio/asio/AsioDevice.hpp and audio/DeviceManager.hpp.
class MiniaudioBackend {
public:
    MiniaudioBackend(AudioIo& io);
    ~MiniaudioBackend();

    MiniaudioBackend(const MiniaudioBackend&) = delete;
    MiniaudioBackend& operator=(const MiniaudioBackend&) = delete;

    // Every output and input device of one sound system. Returns false
    // (with a reason) when that sound system is not available at all.
    static bool enumerate(MiniaudioBackendKind kind, MiniaudioDeviceList& list,
                          std::string& error);

    // Opens the default playback device at io.sampleRate() / io.blockSize().
    // Returns false if the device cannot be initialized -- caller falls back
    // to the null backend.
    bool start();

    // Opens and starts a chosen device. A machine without a usable input
    // still opens, playback-only. On failure lastError() says why.
    bool open(const MiniaudioOpenParams& params);

    void stop();

    bool isOpen() const noexcept;
    const MiniaudioOpenInfo& info() const noexcept;

    // True once after the device stopped on its own (unplugged, taken by
    // another program). The owner then closes and reopens.
    bool consumeDeviceLost() noexcept;

    const std::string& lastError() const noexcept { return err_; }

private:
    AudioIo&     io_;
    std::string  err_;
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace hem::audio
