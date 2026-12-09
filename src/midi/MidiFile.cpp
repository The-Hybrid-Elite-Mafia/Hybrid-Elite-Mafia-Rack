#include "midi/MidiFile.hpp"

#include <algorithm>
#include <cstdio>

namespace hem::midi {

namespace {

void writeBe32(std::vector<std::uint8_t>& out, std::uint32_t v) {
    out.push_back(static_cast<std::uint8_t>((v >> 24) & 0xFF));
    out.push_back(static_cast<std::uint8_t>((v >> 16) & 0xFF));
    out.push_back(static_cast<std::uint8_t>((v >>  8) & 0xFF));
    out.push_back(static_cast<std::uint8_t>( v        & 0xFF));
}

void writeBe16(std::vector<std::uint8_t>& out, std::uint16_t v) {
    out.push_back(static_cast<std::uint8_t>((v >> 8) & 0xFF));
    out.push_back(static_cast<std::uint8_t>( v       & 0xFF));
}

void writeVarLen(std::vector<std::uint8_t>& out, std::uint32_t v) {
    std::uint8_t bytes[5];
    int n = 0;
    bytes[n++] = static_cast<std::uint8_t>(v & 0x7F);
    while ((v >>= 7) != 0) bytes[n++] = static_cast<std::uint8_t>((v & 0x7F) | 0x80);
    for (int i = n - 1; i >= 0; --i) out.push_back(bytes[i]);
}

struct TrackEvent {
    std::uint32_t tick = 0;
    std::vector<std::uint8_t> bytes;
    int priority = 0; // lower priority goes first when ticks tie (tempo before notes)
};

} // namespace

std::vector<std::uint8_t> MidiFile::buildBytes() const {
    std::vector<std::uint8_t> out;

    // ---- Header chunk ----
    out.insert(out.end(), {'M','T','h','d'});
    writeBe32(out, 6);
    writeBe16(out, 0);                       // format 0
    writeBe16(out, 1);                       // 1 track
    writeBe16(out, static_cast<std::uint16_t>(ticksPerQuarter_));

    // ---- Collect events ----
    std::vector<TrackEvent> events;
    // Tempo meta: FF 51 03 tt tt tt
    {
        const std::uint32_t microPerQuarter =
            static_cast<std::uint32_t>(60000000.0 / bpm_);
        TrackEvent ev{};
        ev.tick = 0;
        ev.bytes = {0xFF, 0x51, 0x03,
                    static_cast<std::uint8_t>((microPerQuarter >> 16) & 0xFF),
                    static_cast<std::uint8_t>((microPerQuarter >>  8) & 0xFF),
                    static_cast<std::uint8_t>( microPerQuarter        & 0xFF)};
        ev.priority = -1;
        events.push_back(ev);
    }

    for (const Note& n : notes_) {
        const std::uint32_t t0 = static_cast<std::uint32_t>(std::max(0, n.startTick));
        const std::uint32_t t1 = t0 + static_cast<std::uint32_t>(std::max(1, n.lengthTicks));
        TrackEvent on{};
        on.tick = t0;
        on.bytes = {static_cast<std::uint8_t>(0x90 | (n.channel & 0x0F)),
                    static_cast<std::uint8_t>(n.pitch & 0x7F),
                    static_cast<std::uint8_t>(n.velocity & 0x7F)};
        events.push_back(on);

        TrackEvent off{};
        off.tick = t1;
        off.bytes = {static_cast<std::uint8_t>(0x80 | (n.channel & 0x0F)),
                     static_cast<std::uint8_t>(n.pitch & 0x7F),
                     0};
        events.push_back(off);
    }

    std::stable_sort(events.begin(), events.end(),
                     [](const TrackEvent& a, const TrackEvent& b) {
                         if (a.tick != b.tick) return a.tick < b.tick;
                         return a.priority < b.priority;
                     });

    // ---- Track chunk ----
    std::vector<std::uint8_t> track;
    std::uint32_t prevTick = 0;
    for (const auto& ev : events) {
        writeVarLen(track, ev.tick - prevTick);
        track.insert(track.end(), ev.bytes.begin(), ev.bytes.end());
        prevTick = ev.tick;
    }
    // End of Track meta event (FF 2F 00).
    writeVarLen(track, 0);
    track.push_back(0xFF); track.push_back(0x2F); track.push_back(0x00);

    out.insert(out.end(), {'M','T','r','k'});
    writeBe32(out, static_cast<std::uint32_t>(track.size()));
    out.insert(out.end(), track.begin(), track.end());
    return out;
}

bool MidiFile::writeToFile(const std::string& path) const {
    const auto bytes = buildBytes();
    std::FILE* f = std::fopen(path.c_str(), "wb");
    if (!f) return false;
    const auto written = std::fwrite(bytes.data(), 1, bytes.size(), f);
    std::fclose(f);
    return written == bytes.size();
}

} // namespace hem::midi
