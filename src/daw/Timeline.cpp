#include "daw/Timeline.hpp"
#include "project/WavIo.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>

namespace hem {

void Track::addClip(std::shared_ptr<SourceBuffer> src, ClipPlacement place,
                    std::string name) {
    if (!src) return;
    ClipOnTimeline c;
    c.source = std::move(src);
    c.clip   = AudioClip(std::move(name), c.source->numChannels,
                         c.source->frames());
    c.clip.placement() = place;
    clips_.push_back(std::move(c));
}

Timeline::Timeline(int sampleRate) : sampleRate_(sampleRate) {
    rebuildSnapshot();
}

int Timeline::addTrack(std::string name) {
    tracks_.emplace_back(std::move(name));
    rebuildSnapshot();
    return static_cast<int>(tracks_.size()) - 1;
}

bool Timeline::importWav(int trackIdx, const std::string& wavPath,
                         std::int64_t startSample, float clipGain) {
    if (trackIdx < 0 || trackIdx >= numTracks()) return false;
    auto buf = hem::project::readWav(wavPath);
    if (buf.numFrames() == 0) return false;

    auto src = std::make_shared<SourceBuffer>();
    src->sampleRate  = buf.sampleRate;
    src->numChannels = buf.numChannels;
    src->channels    = std::move(buf.channels);

    ClipPlacement place;
    place.timelineStartSamples = startSample;
    place.lengthSamples        = src->frames();
    place.sourceOffsetSamples  = 0;
    place.gainLinear           = clipGain;

    return addClipToTrack(trackIdx, std::move(src), place,
                          wavPath.substr(wavPath.find_last_of("/\\") + 1));
}

bool Timeline::addClipToTrack(int trackIdx, std::shared_ptr<SourceBuffer> src,
                              ClipPlacement place, std::string name) {
    if (trackIdx < 0 || trackIdx >= numTracks() || !src) return false;
    tracks_[static_cast<std::size_t>(trackIdx)].addClip(std::move(src), place,
                                                       std::move(name));
    rebuildSnapshot();
    return true;
}

void Timeline::clear() {
    tracks_.clear();
    rebuildSnapshot();
}

void Timeline::assignTracksFrom(const Timeline& other) {
    tracks_ = other.tracks_;
    rebuildSnapshot();
}

bool Timeline::anyTrackSoloed() const noexcept {
    for (const auto& t : tracks_) if (t.solo()) return true;
    return false;
}

void Timeline::rebuildSnapshot() {
    auto fresh        = std::make_unique<TimelineSnapshot>();
    fresh->sampleRate = sampleRate_;
    fresh->tracks.reserve(tracks_.size());
    for (const auto& tr : tracks_) {
        TrackSnap ts;
        ts.gain  = tr.gain();
        ts.pan   = tr.pan();
        ts.mute  = tr.mute();
        ts.solo  = tr.solo();
        ts.clips = tr.clips();
        fresh->anySolo = fresh->anySolo || ts.solo;
        fresh->tracks.push_back(std::move(ts));
    }
    cell_.publish(std::move(fresh));
}

void Timeline::renderBlock(std::int64_t tlStart, int numFrames,
                           float* outStereo) const noexcept {
    const SnapshotPin snap = cell_.pin();
    renderBlockFrom(*snap, tlStart, numFrames, outStereo);
}

void Timeline::renderBlockFrom(const TimelineSnapshot& s,
                               std::int64_t tlStart, int numFrames,
                               float* outStereo) noexcept {
    if (!outStereo || numFrames <= 0) return;
    for (int i = 0; i < numFrames; ++i) {
        outStereo[2 * i    ] = 0.0f;
        outStereo[2 * i + 1] = 0.0f;
    }
    const bool soloing = s.anySolo;

    for (const auto& tr : s.tracks) {
        if (tr.mute)             continue;
        if (soloing && !tr.solo) continue;

        const float g   = tr.gain;
        const float pan = std::clamp(tr.pan, -1.0f, 1.0f);
        // Equal-power pan.
        const float ang = (pan + 1.0f) * 0.25f * 3.14159265358979f;
        const float gL  = std::cos(ang) * g;
        const float gR  = std::sin(ang) * g;

        for (const auto& cot : tr.clips) {
            const auto& pl   = cot.clip.placement();
            const auto  src  = cot.source.get();
            if (!src || src->channels.empty())    continue;
            if (pl.lengthSamples <= 0)            continue;

            const std::int64_t clipEnd = pl.timelineStartSamples + pl.lengthSamples;
            const std::int64_t blockEnd= tlStart + numFrames;
            if (clipEnd <= tlStart || pl.timelineStartSamples >= blockEnd)
                continue;

            const std::int64_t beg = std::max(tlStart, pl.timelineStartSamples);
            const std::int64_t end = std::min(blockEnd, clipEnd);
            const int srcCh        = src->numChannels;

            for (std::int64_t t = beg; t < end; ++t) {
                const std::int64_t srcIdx = cot.clip.timelineToSource(t);
                if (srcIdx < 0 || srcIdx >= src->frames()) continue;

                float sL, sR;
                if (srcCh >= 2) {
                    sL = src->channels[0][static_cast<std::size_t>(srcIdx)];
                    sR = src->channels[1][static_cast<std::size_t>(srcIdx)];
                } else {
                    sL = sR = src->channels[0][static_cast<std::size_t>(srcIdx)];
                }
                const float cg = cot.clip.gainAt(t);
                const int   oi = static_cast<int>(t - tlStart);
                outStereo[2 * oi    ] += sL * cg * gL;
                outStereo[2 * oi + 1] += sR * cg * gR;
            }
        }
    }
}

} // namespace hem
