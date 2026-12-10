#include "instruments/Sfz.hpp"
#include "midi/MidiNote.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <sstream>

namespace hem::instruments {

namespace {

std::string trim(const std::string& s) {
    std::size_t a = 0, b = s.size();
    while (a < b && std::isspace(static_cast<unsigned char>(s[a]))) ++a;
    while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1]))) --b;
    return s.substr(a, b - a);
}

std::string stripComment(const std::string& line) {
    const auto p = line.find("//");
    return (p == std::string::npos) ? line : line.substr(0, p);
}

} // namespace

bool SfzInstrument::parseString(const std::string& sfzText) {
    regions_.clear();
    std::istringstream in(sfzText);
    std::string line;
    bool inRegion = false;
    SfzRegion cur{};

    while (std::getline(in, line)) {
        line = trim(stripComment(line));
        if (line.empty()) continue;

        // Headers: <region>, <group>, <global>. We flatten group/global defaults
        // back into each region (keeps this parser simple + correct for forged packs).
        if (line.rfind('<', 0) == 0) {
            if (inRegion) { regions_.push_back(cur); cur = {}; }
            inRegion = (line.find("<region>") != std::string::npos);
            continue;
        }

        if (!inRegion) continue;

        std::istringstream ls(line);
        std::string tok;
        while (ls >> tok) {
            const auto eq = tok.find('=');
            if (eq == std::string::npos) continue;
            const std::string key = tok.substr(0, eq);
            const std::string val = tok.substr(eq + 1);
            if (key == "sample")               cur.sample      = val;
            else if (key == "lokey")           cur.loKey       = std::atoi(val.c_str());
            else if (key == "hikey")           cur.hiKey       = std::atoi(val.c_str());
            else if (key == "lovel")           cur.loVel       = std::atoi(val.c_str());
            else if (key == "hivel")           cur.hiVel       = std::atoi(val.c_str());
            else if (key == "pitch_keycenter") cur.pitchKeyCenter = std::atoi(val.c_str());
            else if (key == "loop_mode")       cur.loopEnabled = (val == "loop_continuous" || val == "loop_sustain");
            else if (key == "loop_start")      cur.loopStart   = std::atoll(val.c_str());
            else if (key == "loop_end")        cur.loopEnd     = std::atoll(val.c_str());
            else if (key == "volume")          cur.volumeDb    = static_cast<float>(std::atof(val.c_str()));
            else if (key == "tune")            cur.tuneCents   = std::atoi(val.c_str());
        }
    }
    if (inRegion) regions_.push_back(cur);
    return !regions_.empty();
}

bool SfzInstrument::loadFromFile(const std::string& path) {
    std::ifstream f(path);
    if (!f) return false;
    std::stringstream ss;
    ss << f.rdbuf();
    return parseString(ss.str());
}

bool SfzInstrument::writeSfz(const std::string& path, const std::vector<SfzRegion>& regions) {
    std::FILE* f = std::fopen(path.c_str(), "wb");
    if (!f) return false;
    std::fprintf(f, "// Hybrid Elite Mafia -- RiffForge Studio 1-Note Forger\n");
    std::fprintf(f, "<global>\n");
    std::fprintf(f, "ampeg_attack=0.005 ampeg_release=0.200\n\n");
    for (const auto& r : regions) {
        std::fprintf(f, "<region>\n");
        std::fprintf(f, "sample=%s\n", r.sample.c_str());
        std::fprintf(f, "lokey=%d hikey=%d\n", r.loKey, r.hiKey);
        std::fprintf(f, "lovel=%d hivel=%d\n", r.loVel, r.hiVel);
        std::fprintf(f, "pitch_keycenter=%d\n", r.pitchKeyCenter);
        if (r.loopEnabled) {
            std::fprintf(f, "loop_mode=loop_continuous loop_start=%lld loop_end=%lld\n",
                         static_cast<long long>(r.loopStart),
                         static_cast<long long>(r.loopEnd));
        }
        std::fprintf(f, "volume=%.2f tune=%d\n\n", static_cast<double>(r.volumeDb), r.tuneCents);
    }
    std::fclose(f);
    return true;
}

std::vector<SampleLayer>
SfzInstrument::buildLayers(const std::string& basePath,
                           LoadedWav (*loader)(const std::string& absPath)) const {
    std::vector<SampleLayer> layers;
    for (const auto& r : regions_) {
        const std::string abs = basePath.empty() ? r.sample : basePath + "/" + r.sample;
        LoadedWav w = loader ? loader(abs) : LoadedWav{};
        if (!w.ok) continue;
        SampleLayer L{};
        L.name        = r.sample;
        L.numChannels = w.numChannels;
        L.sampleRate  = w.sampleRate;
        L.rootHz      = hem::midi::midiToHz(static_cast<std::uint8_t>(r.pitchKeyCenter));
        L.minVelocity = static_cast<std::uint8_t>(std::clamp(r.loVel, 0, 127));
        L.maxVelocity = static_cast<std::uint8_t>(std::clamp(r.hiVel, 0, 127));
        L.samples     = std::move(w.samples);
        L.loopEnabled = r.loopEnabled;
        L.loopStart   = r.loopStart;
        L.loopEnd     = r.loopEnd;
        layers.push_back(std::move(L));
    }
    return layers;
}

} // namespace hem::instruments
