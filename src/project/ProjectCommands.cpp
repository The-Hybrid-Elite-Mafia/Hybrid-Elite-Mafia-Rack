#include "project/ProjectCommands.hpp"

#include "daw/Timeline.hpp"
#include "project/BounceEngine.hpp"
#include "project/HemProject.hpp"
#include "project/WavIo.hpp"
#include "ui/ControlManifest.hpp"
#include "ui/EngineGlue.hpp"
#include "ui/ParamBus.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <ctime>
#include <filesystem>
#include <memory>
#include <sstream>

namespace hem::project {

namespace {

std::string timestampedName(const std::string& stem, const std::string& ext) {
    using namespace std::chrono;
    const auto t = system_clock::to_time_t(system_clock::now());
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    char buf[64];
    std::strftime(buf, sizeof(buf), "%Y%m%d_%H%M%S", &tm);
    return stem + "_" + buf + ext;
}

HemProject snapshotFromGlue(hem::ui::EngineGlue& glue, hem::ui::ParamBus& bus,
                            const std::string& clipsDir,
                            const std::string& clipsRelPrefix) {
    HemProject p;
    p.bpm = static_cast<double>(bus.get(hem::ui::ParamId::SessionBpm));
    for (int i = 0; i < glue.timeline().numTracks(); ++i) {
        const auto& t = glue.timeline().track(i);
        TrackEntry e;
        e.name         = t.name();
        e.channelCount = 2;
        e.volumeDb     = 20.0f * std::log10(std::max(1e-6f, t.gain()));
        e.pan          = t.pan();
        e.muted        = t.mute();
        e.solo         = t.solo();
        p.tracks.push_back(std::move(e));

        int ci = 0;
        for (const auto& cot : t.clips()) {
            const auto& src = cot.source;
            if (!src || src->frames() == 0) continue;
            const std::string fname =
                "t" + std::to_string(i) + "_c" + std::to_string(ci) + ".wav";
            const std::string abs = clipsDir + "/" + fname;

            WavBuffer wb;
            wb.sampleRate  = src->sampleRate;
            wb.numChannels = src->numChannels;
            wb.channels    = src->channels;
            writeWav(abs, wb, WavFormat::Float32);

            AudioClipEntry ce;
            ce.trackIndex           = i;
            ce.name                 = cot.clip.name();
            ce.wavPath              = clipsRelPrefix + "/" + fname;
            ce.timelineStartSamples = cot.clip.placement().timelineStartSamples;
            ce.lengthSamples        = cot.clip.placement().lengthSamples;
            ce.sourceOffsetSamples  = cot.clip.placement().sourceOffsetSamples;
            ce.gainLinear           = cot.clip.placement().gainLinear;
            ce.fadeInSamples        = cot.clip.placement().fadeInSamples;
            ce.fadeOutSamples       = cot.clip.placement().fadeOutSamples;
            ce.looped               = cot.clip.placement().looped;
            p.audioClips.push_back(std::move(ce));
            ++ci;
        }
    }
    return p;
}

void restoreClipsIntoGlue(const HemProject& p, hem::ui::EngineGlue& glue,
                          const std::string& projFileDir) {
    auto& tl = glue.timeline();
    // Add any missing tracks so clip indices resolve.
    for (std::size_t i = 0; i < p.tracks.size(); ++i) {
        while (tl.numTracks() <= static_cast<int>(i))
            tl.addTrack(p.tracks[i].name);
        tl.track(static_cast<int>(i)).setName(p.tracks[i].name);
        tl.track(static_cast<int>(i)).setGain(
            std::pow(10.0f, p.tracks[i].volumeDb / 20.0f));
        tl.track(static_cast<int>(i)).setPan (p.tracks[i].pan);
        tl.track(static_cast<int>(i)).setMute(p.tracks[i].muted);
        tl.track(static_cast<int>(i)).setSolo(p.tracks[i].solo);
    }
    for (const auto& c : p.audioClips) {
        if (c.trackIndex < 0 || c.trackIndex >= tl.numTracks()) continue;
        const std::string path = c.wavPath.rfind('/') == 0
            ? c.wavPath
            : (projFileDir + "/" + c.wavPath);
        auto wav = readWav(path);
        if (wav.numFrames() == 0) continue;
        auto src = std::make_shared<hem::SourceBuffer>();
        src->sampleRate  = wav.sampleRate;
        src->numChannels = wav.numChannels;
        src->channels    = std::move(wav.channels);
        hem::ClipPlacement pl;
        pl.timelineStartSamples = c.timelineStartSamples;
        pl.lengthSamples        = c.lengthSamples;
        pl.sourceOffsetSamples  = c.sourceOffsetSamples;
        pl.gainLinear           = c.gainLinear;
        pl.fadeInSamples        = c.fadeInSamples;
        pl.fadeOutSamples       = c.fadeOutSamples;
        pl.looped               = c.looped;
        tl.track(c.trackIndex).addClip(std::move(src), pl, c.name);
    }
}

} // namespace

std::string dispatchFileCommands(hem::ui::EngineGlue& glue,
                                 hem::ui::ParamBus&   bus,
                                 const std::string&   projectDir) {
    std::error_code ec;
    std::filesystem::create_directories(projectDir, ec);

    if (bus.consume(hem::ui::ParamId::FileNew)) {
        auto& tl = glue.timeline();
        while (tl.numTracks() > 0) tl.track(0).clips().clear(),
                                    (void)0;  // can't remove tracks today
        return "[FILE] New project (cleared all clips).";
    }

    if (bus.consume(hem::ui::ParamId::FileSave)) {
        const std::string stem = timestampedName("session", "");
        const std::string path = projectDir + "/" + stem + ".hemproj";
        const std::string clipsAbs = projectDir + "/" + stem + "_clips";
        std::filesystem::create_directories(clipsAbs, ec);
        const auto p = snapshotFromGlue(glue, bus, clipsAbs, stem + "_clips");
        if (p.writeToFile(path))
            return "[FILE] Saved " + path +
                   " (" + std::to_string(p.audioClips.size()) + " clips)";
        return "[FILE] Save FAILED to " + path;
    }

    if (bus.consume(hem::ui::ParamId::FileOpen)) {
        // Load most-recent .hemproj in projectDir, if any.
        std::filesystem::path pick;
        std::filesystem::file_time_type best{};
        for (auto& de : std::filesystem::directory_iterator(projectDir, ec)) {
            if (!de.is_regular_file()) continue;
            if (de.path().extension() != ".hemproj") continue;
            auto t = std::filesystem::last_write_time(de.path(), ec);
            if (pick.empty() || t > best) { pick = de.path(); best = t; }
        }
        if (pick.empty())
            return "[FILE] Open: no .hemproj files in " + projectDir;
        bool ok = false;
        auto p = HemProject::loadFromFile(pick.string(), &ok);
        if (!ok) return "[FILE] Open FAILED: " + pick.string();
        bus.set(hem::ui::ParamId::SessionBpm, static_cast<float>(p.bpm));
        restoreClipsIntoGlue(p, glue, pick.parent_path().string());
        return "[FILE] Opened " + pick.string() +
               " (" + std::to_string(p.tracks.size()) + " tracks, " +
               std::to_string(p.audioClips.size()) + " clips)";
    }

    if (bus.consume(hem::ui::ParamId::FileBounceMaster)) {
        const std::string path =
            projectDir + "/" + timestampedName("master", ".wav");
        if (bounceToWav(glue, bus, path, 8.0))
            return "[FILE] Bounced master -> " + path;
        return "[FILE] Bounce FAILED to " + path;
    }

    if (bus.consume(hem::ui::ParamId::FileExportStems)) {
        const std::string stemDir =
            projectDir + "/" + timestampedName("stems", "");
        std::filesystem::create_directories(stemDir, ec);
        const int n = bounceTimelineStemsToDir(glue, bus, stemDir, 8.0);
        return "[FILE] Exported " + std::to_string(n) + " track stem(s) -> " + stemDir;
    }

    if (bus.consume(hem::ui::ParamId::FileImportStems)) {
        // Placeholder: import every .wav in projectDir onto fresh tracks
        // at Bar 1. Real IFileDialog hook lands on Windows.
        auto& tl = glue.timeline();
        int imported = 0;
        for (auto& de : std::filesystem::directory_iterator(projectDir, ec)) {
            if (!de.is_regular_file()) continue;
            if (de.path().extension() != ".wav") continue;
            const int idx = tl.addTrack(de.path().stem().string());
            if (tl.importWav(idx, de.path().string(), 0)) ++imported;
        }
        return "[FILE] Imported " + std::to_string(imported) +
               " WAV(s) from " + projectDir;
    }

    return {};
}

} // namespace hem::project
