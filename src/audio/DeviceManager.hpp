#pragma once

// One place to list, choose, open and remember the sound device.
//
// It covers every way this program can reach hardware:
//   * WASAPI (Windows), shared or exclusive mode      -- through miniaudio
//   * ASIO drivers (Windows), e.g. the Aveek F-5A     -- through AsioDevice
//   * the native sound system on Linux / macOS        -- through miniaudio
//   * a silent null device (no hardware; used on CI)  -- through miniaudio
//
// Threading: create the DeviceManager and make every call on it from one
// thread (the UI thread). ASIO drivers must be controlled from the thread
// that created them. Only the audio callback runs elsewhere.

#include "audio/AudioIo.hpp"
#include "audio/asio/AsioDriverRegistry.hpp"

#include <cstdint>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

namespace hem::audio {

enum class DeviceBackend {
    Wasapi,   // Windows sound system (shared or exclusive)
    Asio,     // an ASIO driver (Windows)
    System,   // the platform's own sound system on Linux / macOS
    Null,     // silent device, no hardware
};

enum class DeviceShareMode {
    Shared,      // other programs can play at the same time
    Exclusive,   // WASAPI exclusive: this program owns the device
};

// One selectable device, as shown in a device menu.
struct DeviceEntry {
    DeviceBackend backend = DeviceBackend::Null;
    std::string   id;                 // pass back in DeviceSpec::deviceId / inputDeviceId
    std::string   name;               // what to show the user
    bool          isDefault = false;  // the system's default device
    bool          supportsExclusive = false;
    bool          supportsInput     = false;   // can be chosen as the input side
    bool          supportsOutput    = false;   // can be chosen as the output side
};

// Everything needed to open a device. Also what is saved to disk.
struct DeviceSpec {
    DeviceBackend   backend = DeviceBackend::Null;
    std::string     deviceId;         // output device id, or the ASIO driver name; empty = default
    std::string     deviceName;       // for messages and the settings file
    std::string     inputDeviceId;    // input device id (not used by ASIO); empty = default
    std::string     inputDeviceName;
    DeviceShareMode shareMode = DeviceShareMode::Shared;
    int sampleRate          = 0;   // 0 = the engine's rate; any other value must equal it
    int bufferFrames        = 0;   // 0 = the device's preferred size
    int inputChannels       = 2;   // inputs to record from: 0, 1 or 2
    int inputChannelOffset  = 0;   // first input channel of the device to use (0 = channel 1)
    int outputChannelOffset = 0;   // first output channel of the stereo pair (0 = channels 1+2)
};

// What happened when a device was opened, and what is running now.
struct DeviceReport {
    bool        ok = false;
    std::string error;         // plain-English reason when ok is false
    std::string message;       // plain-English remarks (fallbacks, adjustments)
    bool        usedFallback = false;   // the saved device was not available

    DeviceSpec  spec;          // the spec that is open
    std::string backendName;   // "ASIO", "WASAPI", "ALSA", "Null", ...
    std::string deviceName;
    std::string inputDeviceName;
    bool   exclusive        = false;
    int    sampleRate       = 0;   // the rate the engine is called at
    int    deviceSampleRate = 0;   // the rate the hardware runs at
    int    bufferFrames     = 0;
    int    inputChannels    = 0;   // inputs in use (0..2)
    int    outputChannels   = 0;   // outputs in use (1..2)
    int    deviceInputChannels  = 0;
    int    deviceOutputChannels = 0;

    // In sample frames at the engine rate. For ASIO these are the driver's
    // own figures (latencyReportedByDriver = true). For every other backend
    // they are an estimate from the device buffer size.
    int    inputLatencyFrames  = 0;
    int    outputLatencyFrames = 0;
    bool   latencyReportedByDriver = false;
};

inline constexpr const char* kAudioDeviceSettingsFile = "audio_device.json";

class DeviceManager {
public:
    explicit DeviceManager(AudioIo& io);
    ~DeviceManager();

    DeviceManager(const DeviceManager&)            = delete;
    DeviceManager& operator=(const DeviceManager&) = delete;

    // --- Listing -----------------------------------------------------------
    // Every device that can be picked as the output / input side. An ASIO
    // driver is one device with both sides and appears in both lists. Never
    // throws; the silent null device is always the last entry.
    std::vector<DeviceEntry> listOutputDevices() const;
    std::vector<DeviceEntry> listInputDevices() const;

    // A spec that opens `output` with default settings.
    static DeviceSpec specFor(const DeviceEntry& output);
    // The platform's default device: WASAPI shared on Windows, the native
    // sound system elsewhere.
    static DeviceSpec defaultSpec();
    static DeviceSpec nullSpec();

    // --- Opening -----------------------------------------------------------
    // Closes whatever is open, opens `spec` and starts audio. The report
    // says what was negotiated, or why it failed.
    DeviceReport open(const DeviceSpec& spec);

    // Opens the device saved in `folder`/audio_device.json. If there is no
    // saved device, or it cannot be opened (unplugged, driver removed), the
    // default device is opened instead and the report says so.
    DeviceReport openSavedOrDefault(const std::filesystem::path& folder);

    // Closes and reopens the current spec. For an ASIO device the buffer size
    // is taken from the driver again (the size it announced, or the one it
    // now prefers), because that is what a driver restart request is about.
    DeviceReport reopen();

    void close();
    bool isOpen() const noexcept;

    // --- While running (poll from the UI thread, e.g. once per frame) ------
    // True once when the device needs to be reopened: an ASIO driver sent a
    // reset request, changed its buffer size or sample rate, or a device was
    // unplugged. Answer it by calling reopen().
    bool pollReopenRequest() noexcept;

    // True once when an ASIO driver changed its latencies; status() already
    // holds the new figures when this returns.
    bool pollLatencyChange();

    const DeviceReport& status() const noexcept { return report_; }
    int inputLatencyFrames() const noexcept  { return report_.inputLatencyFrames; }
    int outputLatencyFrames() const noexcept { return report_.outputLatencyFrames; }

    // Dropouts reported by the ASIO driver since the device opened.
    std::uint64_t xrunCount() const noexcept;

    // Opens the ASIO driver's own settings window. False if no ASIO device
    // is open or the driver has none.
    bool showAsioControlPanel();

    // --- Settings file -----------------------------------------------------
    static bool saveSpec(const std::filesystem::path& folder, const DeviceSpec& spec,
                         std::string& error);
    static bool loadSpec(const std::filesystem::path& folder, DeviceSpec& spec,
                         std::string& error);

    // --- Wiring ------------------------------------------------------------
    // Where ASIO drivers come from. Defaults to the Windows registry; the
    // verification gates install an in-process fake driver here.
    void setAsioProvider(AsioDriverProvider provider);
    // The application's main window (HWND on Windows), handed to ASIO drivers.
    void setNativeWindowHandle(void* handle) noexcept { windowHandle_ = handle; }

private:
    struct Impl;
    AudioIo&              io_;
    std::unique_ptr<Impl> impl_;
    DeviceReport          report_;
    DeviceSpec            lastSpec_;
    bool                  haveLastSpec_ = false;
    void*                 windowHandle_ = nullptr;
};

const char* deviceBackendLabel(DeviceBackend backend) noexcept;

} // namespace hem::audio
