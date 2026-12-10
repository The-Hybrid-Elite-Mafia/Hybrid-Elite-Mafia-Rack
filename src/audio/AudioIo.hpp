#pragma once

#include "audio/CaptureBuffer.hpp"
#include "ui/EngineGlue.hpp"
#include "ui/ParamBus.hpp"

#include <cstddef>
#include <cstdint>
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
    // Live: driven by the sound device callback; captures input and plays
    // the metronome. Offline: driven by a bounce on its own EngineGlue;
    // never captures and never clicks.
    enum class Mode { Live, Offline };

    AudioIo(double sampleRate, std::size_t blockSize,
            hem::ui::EngineGlue& glue, const hem::ui::ParamBus& bus,
            Mode mode = Mode::Live);

    // Process `blockSize` stereo frames. `inInterleaved` may be null for
    // playback-only. Writes interleaved stereo float samples to
    // `outInterleaved` (2*blockSize samples).
    //
    // Real-time safe: no heap allocation or release, no locks, no I/O.
    void processBlock(const float* inInterleaved, float* outInterleaved) noexcept;

    // Same, for any frame count: a sound device may ask for more or fewer
    // frames than `blockSize` on any callback. `inInterleaved` must hold
    // numFrames * inputChannels() samples, `outInterleaved` 2 * numFrames.
    void process(const float* inInterleaved, float* outInterleaved,
                 std::size_t numFrames) noexcept;

    double sampleRate() const noexcept { return sr_; }
    std::size_t blockSize() const noexcept { return block_; }

    // Monotonic frame counter -- useful for tests.
    std::uint64_t framesWritten() const noexcept { return written_; }

    // Live input capture. The device backend calls processBlock() with
    // interleaved input frames; AudioIo forwards them to the CaptureBuffer
    // while the transport is Recording and the track is armed.
    CaptureBuffer&       capture()       noexcept { return capture_; }
    const CaptureBuffer& capture() const noexcept { return capture_; }
    void setInputChannels(int ch)   noexcept { inputChannels_ = ch; }
    int  inputChannels() const      noexcept { return inputChannels_; }

private:
    void renderChunk(const float* inInterleaved, float* outInterleaved,
                     std::size_t n) noexcept;   // n <= block_

    double                 sr_;
    std::size_t            block_;
    hem::ui::EngineGlue&   glue_;
    const hem::ui::ParamBus& bus_;
    Mode                   mode_;
    std::uint64_t          written_ = 0;

    // Timeline mix for the current block; sized once in the constructor.
    std::vector<float>     tlScratch_;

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
