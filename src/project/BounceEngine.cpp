#include "project/BounceEngine.hpp"
#include "audio/AudioIo.hpp"
#include "daw/Transport.hpp"
#include "midi/PatternForge.hpp"
#include "ui/EngineGlue.hpp"
#include "ui/ParamBus.hpp"

#include <algorithm>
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

// Render `seconds` of `live`'s project on a private engine. `prepare`
// may adjust the private copy (solo a lane, mute tracks) before rendering.
void renderToStereo(const hem::ui::EngineGlue& live,
                    const hem::ui::ParamBus&   bus,
                    double seconds, WavBuffer& out,
                    const Prepare& prepare = {}) {
    const double      sr    = live.sampleRate();
    const std::size_t block = 512;
    const std::size_t totalFrames =
        static_cast<std::size_t>(seconds * sr + 0.5);

    hem::ui::EngineGlue offline(sr);
    offline.copyProjectStateFrom(live);
    offline.pullParams(bus);
    if (prepare) prepare(offline);

    offline.transport().setBpm(static_cast<double>(bus.get(hem::ui::ParamId::SessionBpm)));
    offline.transport().setPositionSamples(0);
    offline.transport().setState(hem::Transport::State::Playing);

    hem::audio::AudioIo io(sr, block, offline, bus,
                           hem::audio::AudioIo::Mode::Offline);

    out.sampleRate  = static_cast<int>(sr);
    out.numChannels = 2;
    out.channels.assign(2, std::vector<float>(totalFrames, 0.0f));

    std::vector<float> interleaved(block * 2, 0.0f);
    std::size_t written = 0;
    while (written < totalFrames) {
        io.processBlock(nullptr, interleaved.data());
        const std::size_t n = std::min(block, totalFrames - written);
        for (std::size_t i = 0; i < n; ++i) {
            out.channels[0][written + i] = interleaved[2 * i    ];
            out.channels[1][written + i] = interleaved[2 * i + 1];
        }
        written += n;
    }
}

} // namespace

WavBuffer renderMix(const hem::ui::EngineGlue& glue, const hem::ui::ParamBus& bus,
                    double seconds) {
    WavBuffer buf;
    renderToStereo(glue, bus, std::max(seconds, 0.0), buf);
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
        renderToStereo(glue, bus, seconds, buf, [lane](hem::ui::EngineGlue& g) {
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
        renderToStereo(glue, bus, seconds, buf, [i](hem::ui::EngineGlue& g) {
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
        std::string safeName = glue.timeline().track(i).name();
        for (auto& c : safeName) {
            if (c == '/' || c == '\\' || c == ':' || c == '*' || c == '?' ||
                c == '"' || c == '<' || c == '>' || c == '|' || c == ' ')
                c = '_';
        }
        const std::string path = outDir + "/" + num + safeName + ".wav";
        if (writeWav(path, buf, fmt)) ++written;
    }
    return written;
}

} // namespace hem::project
