#include "audio/CaptureBuffer.hpp"

#include <algorithm>
#include <cstddef>
#include <memory>
#include <utility>

namespace hem::audio {

namespace {
constexpr double      kRingSeconds = 4.0;
constexpr std::size_t kChunk       = 1024;
}

CaptureBuffer::CaptureBuffer(int sampleRate) : sampleRate_(sampleRate) {
    const auto frames = static_cast<std::size_t>(
        kRingSeconds * static_cast<double>(std::max(sampleRate, 8000)));
    for (auto& r : ring_) r.reset(frames);
    take_.assign(static_cast<std::size_t>(kMaxChannels), std::vector<float>{});
}

void CaptureBuffer::pushInput(const float* in, std::size_t numFrames,
                              int inputChannels,
                              std::int64_t timelinePos) noexcept {
    if (!armed_.load(std::memory_order_acquire)) return;
    if (!in || numFrames == 0 || inputChannels <= 0) return;

    int ch = takeChannels_.load(std::memory_order_acquire);
    if (ch == 0) {
        ch = std::min(inputChannels, kMaxChannels);
        takeStart_.store(timelinePos, std::memory_order_release);
        takeChannels_.store(ch, std::memory_order_release);
    }

    // Write the same number of frames to every channel so the rings can
    // never drift apart, even when they are nearly full.
    std::size_t room = numFrames;
    for (int c = 0; c < ch; ++c) {
        const auto& r = ring_[static_cast<std::size_t>(c)];
        room = std::min(room, r.capacity() - r.sizeApprox());
    }
    if (room < numFrames)
        dropped_.fetch_add(numFrames - room, std::memory_order_relaxed);

    const auto stride = static_cast<std::size_t>(inputChannels);
    float chunk[kChunk];
    for (int c = 0; c < ch; ++c) {
        const auto srcCh = static_cast<std::size_t>(std::min(c, inputChannels - 1));
        auto& r = ring_[static_cast<std::size_t>(c)];
        std::size_t done = 0;
        while (done < room) {
            const std::size_t n = std::min(room - done, kChunk);
            for (std::size_t f = 0; f < n; ++f)
                chunk[f] = in[(done + f) * stride + srcCh];
            r.push(chunk, n);
            done += n;
        }
    }
}

void CaptureBuffer::pump() {
    const int ch = takeChannels_.load(std::memory_order_acquire);
    if (ch <= 0) return;

    // The audio thread fills channel 0 first, so the smallest fill level
    // is the number of complete frames available.
    std::size_t avail = ring_[0].sizeApprox();
    for (int c = 1; c < ch; ++c)
        avail = std::min(avail, ring_[static_cast<std::size_t>(c)].sizeApprox());
    if (avail == 0) return;

    for (int c = 0; c < ch; ++c) {
        auto& col = take_[static_cast<std::size_t>(c)];
        const std::size_t old = col.size();
        col.resize(old + avail);
        ring_[static_cast<std::size_t>(c)].pop(col.data() + old, avail);
    }
}

std::int64_t CaptureBuffer::framesCaptured() {
    pump();
    return static_cast<std::int64_t>(take_[0].size());
}

std::int64_t CaptureBuffer::commitToTimeline(hem::Timeline& tl, int trackIdx,
                                             std::int64_t   startSample) {
    pump();
    const int ch = takeChannels_.load(std::memory_order_acquire);
    if (ch <= 0 || take_[0].empty()) return 0;
    if (trackIdx < 0 || trackIdx >= tl.numTracks()) return 0;

    auto src = std::make_shared<hem::SourceBuffer>();
    src->sampleRate  = sampleRate_;
    src->numChannels = ch;
    src->channels.resize(static_cast<std::size_t>(ch));
    for (int c = 0; c < ch; ++c) {
        src->channels[static_cast<std::size_t>(c)] =
            std::exchange(take_[static_cast<std::size_t>(c)], {});
    }
    takeChannels_.store(0, std::memory_order_release);

    hem::ClipPlacement pl;
    pl.timelineStartSamples = startSample;
    pl.lengthSamples        = src->frames();
    pl.gainLinear           = 1.0f;
    if (startSample < 0) {
        // Starts before the song: slip the leading part off.
        pl.sourceOffsetSamples  = -startSample;
        pl.lengthSamples       -= -startSample;
        pl.timelineStartSamples = 0;
        if (pl.lengthSamples <= 0) return 0;
    }

    tl.addClipToTrack(trackIdx, std::move(src), pl, "take");
    return pl.lengthSamples;
}

void CaptureBuffer::discard() {
    float sink[kChunk];
    for (auto& r : ring_)
        while (r.pop(sink, kChunk) > 0) {}
    for (auto& col : take_) col.clear();
    takeChannels_.store(0, std::memory_order_release);
}

std::int64_t CaptureBuffer::onTransportEdge(hem::Transport::State now,
                                            hem::Timeline&        tl,
                                            int                   trackIdx) {
    const bool wasRecording = (lastState_ == hem::Transport::State::Recording);
    const bool isRecording  = (now        == hem::Transport::State::Recording);
    lastState_ = now;

    if (isRecording) {
        pump();
        return 0;
    }
    if (!wasRecording) {
        discard();
        return 0;
    }
    if (tl.numTracks() == 0) tl.addTrack("REC");
    if (trackIdx < 0 || trackIdx >= tl.numTracks()) trackIdx = tl.numTracks() - 1;
    return commitToTimeline(tl, trackIdx, takeStartSample() - latencyCompensation());
}

} // namespace hem::audio
