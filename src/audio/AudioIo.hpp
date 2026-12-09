#pragma once

#include "audio/CaptureBuffer.hpp"
#include "ui/EngineGlue.hpp"
#include "ui/ParamBus.hpp"

#include <cstddef>
#include <vector>

namespace hem::audio {

// Minimal cross-platform audio-IO facade. On Windows we'll wire it to
// miniaudio (WASAPI / ASIO) later; the interface itself is backend-agnostic
// so the engine code and tests can run headless on Linux CI without a
// sound device.

struct AudioFrame {
    float left  = 0.0f;
    float right = 0.0f;
};

class AudioIo {
public:
    AudioIo(double sampleRate, std::size_t blockSize,
            hem::ui::EngineGlue& glue, hem::ui::ParamBus& bus);

    // Process `blockSize` stereo frames. Zero the inputs for playback-only.
    // Pulls current state from EngineGlue::audioSnapshot() and writes
    // interleaved stereo float samples to `out` (2*blockSize samples).
    void processBlock(const float* inInterleaved, float* outInterleaved);

    double sampleRate() const noexcept { return sr_; }
    std::size_t blockSize() const noexcept { return block_; }

    // Monotonic frame counter -- useful for tests.
    std::uint64_t framesWritten() const noexcept { return written_; }

    // Live input capture. The miniaudio backend calls processBlock() with
    // interleaved input frames; AudioIo forwards them to the CaptureBuffer
    // iff the transport is currently Recording.
    CaptureBuffer&       capture()       noexcept { return capture_; }
    const CaptureBuffer& capture() const noexcept { return capture_; }
    void setInputChannels(int ch)   noexcept { inputChannels_ = ch; }
    int  inputChannels() const      noexcept { return inputChannels_; }

private:
    double                 sr_;
    std::size_t            block_;
    hem::ui::EngineGlue&   glue_;
    hem::ui::ParamBus&     bus_;
    std::uint64_t          written_ = 0;

    // Scratch for the beat engine's tick accumulator.
    double                 beatAccumSec_ = 0.0;
    int                    beatStep_     = 0;

    CaptureBuffer          capture_;
    int                    inputChannels_ = 2;

    // Metronome state.
    float                  clickFreq_   = 1000.0f;
    float                  clickPhase_  = 0.0f;
    int                    clickRemain_ = 0;
};

} // namespace hem::audio
