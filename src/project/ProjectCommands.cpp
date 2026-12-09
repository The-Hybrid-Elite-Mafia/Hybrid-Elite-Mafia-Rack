#include "project/ProjectCommands.hpp"

#include "daw/Timeline.hpp"
#include "project/BounceEngine.hpp"
#include "project/HemProject.hpp"
#include "ui/ControlManifest.hpp"
#include "ui/EngineGlue.hpp"
#include "ui/ParamBus.hpp"

#include <chrono>
#include <ctime>
#include <filesystem>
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

HemProject snapshotFromGlue(hem::ui::EngineGlue& glue, hem::ui::ParamBus& bus) {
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
    }
    return p;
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
        const std::string path =
            projectDir + "/" + timestampedName("session", ".hemproj");
        const auto p = snapshotFromGlue(glue, bus);
        if (p.writeToFile(path))
            return "[FILE] Saved " + path;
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
        return "[FILE] Opened " + pick.string() +
               " (" + std::to_string(p.tracks.size()) + " tracks)";
    }

    if (bus.consume(hem::ui::ParamId::FileBounceMaster)) {
        const std::string path =
            projectDir + "/" + timestampedName("master", ".wav");
        if (bounceToWav(glue, bus, path, 8.0))
            return "[FILE] Bounced master -> " + path;
        return "[FILE] Bounce FAILED to " + path;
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
