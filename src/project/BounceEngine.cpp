#include "project/BounceEngine.hpp"
#include "audio/AudioIo.hpp"
#include "daw/Transport.hpp"
#include "midi/PatternForge.hpp"
#include "ui/EngineGlue.hpp"
#include "ui/ParamBus.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <functional>
#include <string>
#include <system_error>
#include <vector>

namespace hem::project {

namespace {

using Prepare = std::function<void(hem::ui::EngineGlue&)>;

void silenceBeatLanes(hem::ui::EngineGlue& g, int keepLane) {
    // A stem is one source on its own: the solo buttons of the live mix
    // must not silence it.
    for (int s = 0; s < hem::ui::kMixerStrips; ++s) g.setStripSolo(s, false);
    auto edit = g.editBeatPattern();
    for (int lane = 0; lane < hem::midi::kDrumLanes; ++lane) {
        if (lane == keepLane) continue;
        for (auto& st : edit->row(static_cast<hem::midi::DrumLane>(lane)).steps)
            st.on = false;
    }
}

// Render `live`'s project on a private engine. `prepare` may adjust the
// private copy (solo a lane, mute tracks) before rendering.
//
// Exactly `frames` frames are rendered when `ringOut` is false. With
// `ringOut`, the beat engine starts no new notes from `frames` on, and
// rendering goes on until the output has been below -100 dBFS for 0.1 s
// (or kMaxTailSeconds have passed); the result is cut just after the
// last audible sample, and is never shorter than `frames`.
void renderToStereo(const hem::ui::EngineGlue& live,
                    const hem::ui::ParamBus&   bus,
                    std::int64_t frames, WavBuffer& out,
                    const Prepare& prepare = {},
                    bool ringOut = false) {
    const double      sr    = live.sampleRate();
    const std::size_t block = 512;
    const auto        songFrames = static_cast<std::size_t>(std::max<std::int64_t>(frames, 0));

    hem::ui::EngineGlue offline(sr);
    offline.copyProjectStateFrom(live);
    offline.pullParams(bus);
    if (prepare) prepare(offline);

    offline.transport().setBpm(static_cast<double>(bus.get(hem::ui::ParamId::SessionBpm)));
    offline.transport().setPositionSamples(0);
    offline.transport().setState(hem::Transport::State::Playing);

    hem::audio::AudioIo io(sr, block, offline, bus,
                           hem::audio::AudioIo::Mode::Offline);
    if (ringOut) io.setTriggerEnd(frames);

    const std::size_t maxFrames = ringOut
        ? songFrames + static_cast<std::size_t>(kMaxTailSeconds * sr)
        : songFrames;
    const std::size_t quietRun  = static_cast<std::size_t>(0.1 * sr);
    constexpr float   kSilent   = 1.0e-5f;   // -100 dBFS

    out.sampleRate  = static_cast<int>(sr);
    out.numChannels = 2;
    out.channels.assign(2, std::vector<float>{});
    out.channels[0].reserve(maxFrames);
    out.channels[1].reserve(maxFrames);

    std::vector<float> interleaved(block * 2, 0.0f);
    // The master limiter delays the output by its look-ahead: drop that
    // many leading frames so the file starts exactly at song sample 0.
    auto skip = static_cast<std::size_t>(io.latencyFrames());
    std::size_t lastLoud = 0;   // one past the last frame above kSilent
    std::size_t written  = 0;
    while (written < maxFrames) {
        if (written >= songFrames && written - std::max(lastLoud, songFrames) >= quietRun)
            break;
        io.processBlock(nullptr, interleaved.data());
        const std::size_t first = std::min(skip, block);
        skip -= first;
        const std::size_t n = std::min(block - first, maxFrames - written);
        for (std::size_t j = 0; j < n; ++j) {
            const std::size_t i = first + j;
            const float l = interleaved[2 * i], r = interleaved[2 * i + 1];
            out.channels[0].push_back(l);
            out.channels[1].push_back(r);
            if (std::fabs(l) > kSilent || std::fabs(r) > kSilent) lastLoud = written + j + 1;
        }
        written += n;
    }
    const std::size_t keep = ringOut ? std::max(songFrames, std::min(lastLoud, written))
                                     : written;
    out.channels[0].resize(keep);
    out.channels[1].resize(keep);
}

std::int64_t framesOf(double seconds, double sr) {
    return static_cast<std::int64_t>(std::max(seconds, 0.0) * sr + 0.5);
}

bool beatHasNotes(const hem::ui::EngineGlue& g) {
    for (int lane = 0; lane < hem::midi::kDrumLanes; ++lane)
        for (const auto& st : g.beatPattern().row(static_cast<hem::midi::DrumLane>(lane)).steps)
            if (st.on) return true;
    return false;
}

std::string safeFileName(std::string name) {
    for (auto& c : name) {
        if (c == '/' || c == '\\' || c == ':' || c == '*' || c == '?' ||
            c == '"' || c == '<' || c == '>' || c == '|' || c == ' ')
            c = '_';
    }
    return name;
}

} // namespace

WavBuffer renderMix(const hem::ui::EngineGlue& glue, const hem::ui::ParamBus& bus,
                    double seconds) {
    WavBuffer buf;
    renderToStereo(glue, bus, framesOf(seconds, glue.sampleRate()), buf);
    return buf;
}

bool bounceToWav(const hem::ui::EngineGlue& glue, const hem::ui::ParamBus& bus,
                 const std::string& outPath, double seconds, WavFormat fmt) {
    if (seconds <= 0.0) return false;
    return writeWav(outPath, renderMix(glue, bus, seconds), fmt);
}

bool bounceStemsToDir(const hem::ui::EngineGlue& glue, const hem::ui::ParamBus& bus,
                      const std::string& outDir, double seconds, WavFormat fmt) {
    if (seconds <= 0.0) return false;

    std::error_code ec;
    std::filesystem::create_directories(outDir, ec);

    const char* const names[] = {"01_808.wav","02_hats.wav","03_banjo.wav",
                                 "04_slide.wav","05_fiddle.wav"};
    bool allOk = true;
    for (int lane = 0; lane < hem::midi::kDrumLanes; ++lane) {
        WavBuffer buf;
        renderToStereo(glue, bus, framesOf(seconds, glue.sampleRate()), buf,
                       [lane](hem::ui::EngineGlue& g) {
            silenceBeatLanes(g, lane);
            auto& tl = g.timeline();
            for (int j = 0; j < tl.numTracks(); ++j) tl.track(j).setMute(true);
            tl.rebuildSnapshot();
        });
        const std::string path = outDir + "/" + names[lane];
        if (!writeWav(path, buf, fmt)) allOk = false;
    }
    return allOk;
}

int bounceTimelineStemsToDir(const hem::ui::EngineGlue& glue,
                             const hem::ui::ParamBus& bus,
                             const std::string& outDir, double seconds,
                             WavFormat fmt) {
    const int N = glue.timeline().numTracks();
    if (seconds <= 0.0 || N == 0) return 0;

    std::error_code ec;
    std::filesystem::create_directories(outDir, ec);

    int written = 0;
    for (int i = 0; i < N; ++i) {
        WavBuffer buf;
        renderToStereo(glue, bus, framesOf(seconds, glue.sampleRate()), buf,
                       [i](hem::ui::EngineGlue& g) {
            silenceBeatLanes(g, -1);
            auto& tl = g.timeline();
            for (int j = 0; j < tl.numTracks(); ++j) {
                tl.track(j).setMute(j != i);
                tl.track(j).setSolo(false);
            }
            tl.rebuildSnapshot();
        });

        char num[16];
        std::snprintf(num, sizeof(num), "%02d_", i + 1);
        const std::string path = outDir + "/" + num +
                                 safeFileName(glue.timeline().track(i).name()) + ".wav";
        if (writeWav(path, buf, fmt)) ++written;
    }
    return written;
}

std::int64_t songLengthFrames(const hem::ui::EngineGlue& glue,
                              const hem::ui::ParamBus&   bus) {
    const double sr  = glue.sampleRate();
    const double bpm = std::clamp(static_cast<double>(bus.get(hem::ui::ParamId::SessionBpm)),
                                  30.0, 300.0);
    const int    beatsPerBar = std::max(1, glue.transport().tsNumerator());
    const double barFrames   = sr * 60.0 / bpm * beatsPerBar;
    // The 32-step pattern is 32 sixteenths = 8 beats.
    const double patternFrames = sr * 60.0 / bpm * 8.0;
    const double content = std::max(static_cast<double>(glue.timeline().endSamples()),
                                    patternFrames);
    const double bars = std::ceil(content / barFrames - 1e-9);
    return static_cast<std::int64_t>(std::ceil(bars * barFrames));
}

WavBuffer renderSong(const hem::ui::EngineGlue& glue, const hem::ui::ParamBus& bus) {
    WavBuffer buf;
    renderToStereo(glue, bus, songLengthFrames(glue, bus), buf, {}, true);
    return buf;
}

bool bounceSongToWav(const hem::ui::EngineGlue& glue, const hem::ui::ParamBus& bus,
                     const std::string& outPath, WavFormat fmt) {
    return writeWav(outPath, renderSong(glue, bus), fmt);
}

int exportSongStems(const hem::ui::EngineGlue& glue, const hem::ui::ParamBus& bus,
                    const std::string& outDir, WavFormat fmt) {
    std::error_code ec;
    std::filesystem::create_directories(outDir, ec);

    // Every stem is exactly as long as the full-song bounce, so they line
    // up sample for sample when imported at Bar 1. The length is that of
    // the full mix with every solo button off, as the stems are rendered.
    const std::int64_t song  = songLengthFrames(glue, bus);
    WavBuffer fullMix;
    renderToStereo(glue, bus, song, fullMix, [](hem::ui::EngineGlue& g) {
        for (int s = 0; s < hem::ui::kMixerStrips; ++s) g.setStripSolo(s, false);
    }, true);
    const std::int64_t total = fullMix.numFrames();

    // Stems render the song with the beat stopping at the song end, then
    // run to `total` (the ring-out of the full mix).
    const auto stem = [&](const Prepare& prepare) {
        WavBuffer buf;
        renderToStereo(glue, bus, song, buf, prepare, true);
        buf.channels[0].resize(static_cast<std::size_t>(total), 0.0f);
        buf.channels[1].resize(static_cast<std::size_t>(total), 0.0f);
        return buf;
    };

    int written = 0;
    const int N = glue.timeline().numTracks();
    for (int i = 0; i < N; ++i) {
        const WavBuffer buf = stem([i](hem::ui::EngineGlue& g) {
            silenceBeatLanes(g, -1);
            auto& tl = g.timeline();
            for (int j = 0; j < tl.numTracks(); ++j) {
                tl.track(j).setMute(j != i);
                tl.track(j).setSolo(false);
            }
            tl.rebuildSnapshot();
        });
        char num[16];
        std::snprintf(num, sizeof(num), "%02d_", written + 1);
        const std::string path = outDir + "/" + num +
                                 safeFileName(glue.timeline().track(i).name()) + ".wav";
        if (writeWav(path, buf, fmt)) ++written;
    }

    if (beatHasNotes(glue)) {
        const WavBuffer buf = stem([](hem::ui::EngineGlue& g) {
            for (int s = 0; s < hem::ui::kMixerStrips; ++s) g.setStripSolo(s, false);
            auto& tl = g.timeline();
            for (int j = 0; j < tl.numTracks(); ++j) tl.track(j).setMute(true);
            tl.rebuildSnapshot();
        });
        char num[16];
        std::snprintf(num, sizeof(num), "%02d_", written + 1);
        if (writeWav(outDir + "/" + num + "Beat_Forge.wav", buf, fmt)) ++written;
    }
    return written;
}

} // namespace hem::project
