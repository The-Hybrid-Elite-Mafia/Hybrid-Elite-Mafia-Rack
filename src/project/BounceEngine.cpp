#include "project/BounceEngine.hpp"
#include "audio/AudioIo.hpp"
#include "daw/Transport.hpp"
#include "midi/PatternForge.hpp"
#include "ui/EngineGlue.hpp"
#include "ui/ParamBus.hpp"

#include <array>
#include <cstdio>
#include <filesystem>
#include <string>
#include <system_error>
#include <vector>

namespace hem::project {

static void renderToStereo(hem::ui::EngineGlue& glue, hem::ui::ParamBus& bus,
                           double seconds, WavBuffer& out) {
    const double sr      = 48000.0;
    const std::size_t block = 512;
    const std::size_t totalFrames =
        static_cast<std::size_t>(seconds * sr + 0.5);

    // Force transport to Playing so the beat clock advances.
    bus.fire(hem::ui::ParamId::TransportPlay);
    glue.sync(bus);

    hem::audio::AudioIo io(sr, block, glue, bus);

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

    // Leave the transport Stopped afterwards so real-time playback isn't
    // surprised by a lingering "Playing" state from an offline bounce.
    glue.transport().setState(hem::Transport::State::Stopped);
}

bool bounceToWav(hem::ui::EngineGlue& glue, hem::ui::ParamBus& bus,
                 const std::string& outPath, double seconds, WavFormat fmt) {
    if (seconds <= 0.0) return false;
    WavBuffer buf;
    renderToStereo(glue, bus, seconds, buf);
    return writeWav(outPath, buf, fmt);
}

bool bounceStemsToDir(hem::ui::EngineGlue& glue, hem::ui::ParamBus& bus,
                      const std::string& outDir, double seconds, WavFormat fmt) {
    if (seconds <= 0.0) return false;

    std::error_code ec;
    std::filesystem::create_directories(outDir, ec);

    // Snapshot every row's "on" bits so we can restore after each solo pass.
    auto& bp = glue.beatPattern();
    std::array<std::array<bool, hem::midi::kStepCount>,
               static_cast<std::size_t>(hem::midi::kDrumLanes)> original{};
    for (int lane = 0; lane < hem::midi::kDrumLanes; ++lane) {
        auto& row = bp.row(static_cast<hem::midi::DrumLane>(lane));
        for (int s = 0; s < hem::midi::kStepCount; ++s)
            original[static_cast<std::size_t>(lane)][static_cast<std::size_t>(s)] =
                row.steps[static_cast<std::size_t>(s)].on;
    }

    const char* const names[] = {"01_808.wav","02_hats.wav","03_banjo.wav",
                                 "04_slide.wav","05_fiddle.wav"};
    bool allOk = true;
    for (int lane = 0; lane < hem::midi::kDrumLanes; ++lane) {
        // Solo: only this lane keeps its original steps.
        for (int other = 0; other < hem::midi::kDrumLanes; ++other) {
            if (other == lane) continue;
            auto& row = bp.row(static_cast<hem::midi::DrumLane>(other));
            for (auto& st : row.steps) st.on = false;
        }
        WavBuffer buf;
        renderToStereo(glue, bus, seconds, buf);
        const std::string path = outDir + "/" + names[lane];
        if (!writeWav(path, buf, fmt)) allOk = false;

        // Restore all lanes before the next pass.
        for (int other = 0; other < hem::midi::kDrumLanes; ++other) {
            auto& row = bp.row(static_cast<hem::midi::DrumLane>(other));
            for (int s = 0; s < hem::midi::kStepCount; ++s)
                row.steps[static_cast<std::size_t>(s)].on =
                    original[static_cast<std::size_t>(other)][static_cast<std::size_t>(s)];
        }
    }
    return allOk;
}

int bounceTimelineStemsToDir(hem::ui::EngineGlue& glue, hem::ui::ParamBus& bus,
                             const std::string& outDir, double seconds,
                             WavFormat fmt) {
    if (seconds <= 0.0 || glue.timeline().numTracks() == 0) return 0;

    std::error_code ec;
    std::filesystem::create_directories(outDir, ec);

    // Snapshot and silence every beat lane (stems should be clip-only).
    auto& bp = glue.beatPattern();
    std::array<std::array<bool, hem::midi::kStepCount>,
               static_cast<std::size_t>(hem::midi::kDrumLanes)> original{};
    for (int lane = 0; lane < hem::midi::kDrumLanes; ++lane) {
        auto& row = bp.row(static_cast<hem::midi::DrumLane>(lane));
        for (int s = 0; s < hem::midi::kStepCount; ++s) {
            original[static_cast<std::size_t>(lane)][static_cast<std::size_t>(s)] =
                row.steps[static_cast<std::size_t>(s)].on;
            row.steps[static_cast<std::size_t>(s)].on = false;
        }
    }

    // Snapshot every track's mute/solo so we can restore at the end.
    const int N = glue.timeline().numTracks();
    std::vector<bool> mutes(static_cast<std::size_t>(N));
    std::vector<bool> solos(static_cast<std::size_t>(N));
    for (int i = 0; i < N; ++i) {
        mutes[static_cast<std::size_t>(i)] = glue.timeline().track(i).mute();
        solos[static_cast<std::size_t>(i)] = glue.timeline().track(i).solo();
    }

    int written = 0;
    for (int i = 0; i < N; ++i) {
        // Solo-render this track only: mute every other, un-mute this.
        for (int j = 0; j < N; ++j) {
            auto& tr = glue.timeline().track(j);
            tr.setMute(j != i);
            tr.setSolo(false);
        }

        WavBuffer buf;
        renderToStereo(glue, bus, seconds, buf);

        char num[8];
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

    // Restore mute/solo + beat grid.
    for (int i = 0; i < N; ++i) {
        glue.timeline().track(i).setMute(mutes[static_cast<std::size_t>(i)]);
        glue.timeline().track(i).setSolo(solos[static_cast<std::size_t>(i)]);
    }
    for (int lane = 0; lane < hem::midi::kDrumLanes; ++lane) {
        auto& row = bp.row(static_cast<hem::midi::DrumLane>(lane));
        for (int s = 0; s < hem::midi::kStepCount; ++s)
            row.steps[static_cast<std::size_t>(s)].on =
                original[static_cast<std::size_t>(lane)][static_cast<std::size_t>(s)];
    }
    return written;
}

} // namespace hem::project
