#include "audio/CaptureBuffer.hpp"

#include <algorithm>
#include <cstddef>
#include <utility>

namespace hem::audio {

CaptureBuffer::CaptureBuffer(int sampleRate) : sampleRate_(sampleRate) {}

void CaptureBuffer::pushInput(const float* in, std::size_t numFrames,
                              int inputChannels) {
    if (!armed_.load(std::memory_order_acquire)) return;
    if (!in || numFrames == 0 || inputChannels <= 0) return;

    std::lock_guard<std::mutex> g(mu_);
    if (channels_.empty()) {
        channels_.assign(static_cast<std::size_t>(inputChannels),
                         std::vector<float>{});
    }
    const int ch = std::min(inputChannels, static_cast<int>(channels_.size()));
    for (int c = 0; c < ch; ++c) {
        auto& col = channels_[static_cast<std::size_t>(c)];
        const std::size_t before = col.size();
        col.resize(before + numFrames);
        for (std::size_t f = 0; f < numFrames; ++f) {
            col[before + f] = in[f * static_cast<std::size_t>(inputChannels)
                              + static_cast<std::size_t>(c)];
        }
    }
}

std::int64_t CaptureBuffer::commitToTimeline(hem::Timeline& tl, int trackIdx,
                                             std::int64_t   startSample) {
    std::vector<std::vector<float>> taken;
    {
        std::lock_guard<std::mutex> g(mu_);
        if (channels_.empty() || channels_[0].empty()) return 0;
        taken = std::move(channels_);
        channels_.clear();
    }
    if (trackIdx < 0 || trackIdx >= tl.numTracks()) return 0;

    auto src = std::make_shared<hem::SourceBuffer>();
    src->sampleRate  = sampleRate_;
    src->numChannels = static_cast<int>(taken.size());
    src->channels    = std::move(taken);

    hem::ClipPlacement pl;
    pl.timelineStartSamples = startSample;
    pl.lengthSamples        = src->frames();
    pl.gainLinear           = 1.0f;

    tl.track(trackIdx).addClip(std::move(src), pl, "take");
    return pl.lengthSamples;
}

std::int64_t CaptureBuffer::onTransportEdge(hem::Transport::State now,
                                            hem::Timeline&        tl,
                                            int                   trackIdx,
                                            std::int64_t          startSample) {
    const bool wasRecording = (lastState_ == hem::Transport::State::Recording);
    const bool isRecording  = (now        == hem::Transport::State::Recording);
    lastState_ = now;
    if (!wasRecording || isRecording) return 0;
    if (tl.numTracks() == 0) tl.addTrack("REC");
    if (trackIdx < 0 || trackIdx >= tl.numTracks()) trackIdx = tl.numTracks() - 1;
    return commitToTimeline(tl, trackIdx, startSample);
}

void CaptureBuffer::discard() {
    std::lock_guard<std::mutex> g(mu_);
    channels_.clear();
}

std::int64_t CaptureBuffer::framesCaptured() const {
    std::lock_guard<std::mutex> g(mu_);
    if (channels_.empty()) return 0;
    return static_cast<std::int64_t>(channels_[0].size());
}

} // namespace hem::audio
