#include "audio/MiniaudioBackend.hpp"

#include <algorithm>
#include <vector>

// Single-translation-unit miniaudio build. Isolated here so the giant
// header never reaches the rest of the codebase.
#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_ENCODING
#define MA_NO_DECODING
#include "miniaudio.h"

namespace hem::audio {

struct MiniaudioBackend::Impl {
    ma_device device{};
    bool      active = false;
};

MiniaudioBackend::MiniaudioBackend(AudioIo& io)
    : io_(io), impl_(std::make_unique<Impl>()) {}

MiniaudioBackend::~MiniaudioBackend() { stop(); }

static void miniaudio_data_callback(ma_device* dev, void* out,
                                    const void* in, ma_uint32 frames) {
    (void)in;
    auto* io = static_cast<hem::audio::AudioIo*>(dev->pUserData);
    if (!io || !out || frames == 0) return;
    float* outF = static_cast<float*>(out);
    const std::size_t block = io->blockSize();
    ma_uint32 done = 0;
    while (done < frames) {
        const std::size_t n = std::min<std::size_t>(
            block, static_cast<std::size_t>(frames - done));
        if (n == block) {
            io->processBlock(nullptr, outF + 2u * done);
        } else {
            // Partial tail: render into a scratch block then copy.
            static thread_local std::vector<float> scratch;
            scratch.assign(block * 2u, 0.0f);
            io->processBlock(nullptr, scratch.data());
            for (std::size_t i = 0; i < n * 2u; ++i) outF[2u * done + i] = scratch[i];
        }
        done += static_cast<ma_uint32>(n);
    }
}

bool MiniaudioBackend::start() {
    ma_device_config cfg = ma_device_config_init(ma_device_type_playback);
    cfg.playback.format   = ma_format_f32;
    cfg.playback.channels = 2;
    cfg.sampleRate        = static_cast<ma_uint32>(io_.sampleRate());
    cfg.dataCallback      = miniaudio_data_callback;
    cfg.pUserData         = &io_;
    cfg.periodSizeInFrames = static_cast<ma_uint32>(io_.blockSize());

    if (ma_device_init(nullptr, &cfg, &impl_->device) != MA_SUCCESS) {
        err_ = "ma_device_init failed";
        return false;
    }
    if (ma_device_start(&impl_->device) != MA_SUCCESS) {
        err_ = "ma_device_start failed";
        ma_device_uninit(&impl_->device);
        return false;
    }
    impl_->active = true;
    return true;
}

void MiniaudioBackend::stop() {
    if (!impl_) return;
    if (impl_->active) {
        ma_device_uninit(&impl_->device);
        impl_->active = false;
    }
}

} // namespace hem::audio
