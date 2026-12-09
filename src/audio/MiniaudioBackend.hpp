#pragma once

#include "audio/AudioIo.hpp"

#include <memory>
#include <string>

namespace hem::audio {

// Thin wrapper around miniaudio that opens the system default output
// device (WASAPI shared on Windows, ALSA/PulseAudio on Linux, CoreAudio
// on macOS) and drives AudioIo::processBlock from its callback. Built
// only when HEM_BUILD_AUDIO_IO is on. The null fallback is still
// available for CI via the direct AudioIo path.
class MiniaudioBackend {
public:
    MiniaudioBackend(AudioIo& io);
    ~MiniaudioBackend();

    MiniaudioBackend(const MiniaudioBackend&) = delete;
    MiniaudioBackend& operator=(const MiniaudioBackend&) = delete;

    // Opens the default playback device at io.sampleRate() / io.blockSize().
    // Returns false if the device cannot be initialized -- caller falls back
    // to the null backend.
    bool start();
    void stop();

    const std::string& lastError() const noexcept { return err_; }

private:
    AudioIo&     io_;
    std::string  err_;
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace hem::audio
