#pragma once

#include <cstdint>
#include <string_view>

namespace hem::ui {

// Locked HEM RiffForge Studio color palette. Every renderer and the
// asset generator read exact values from here.
struct Rgba {
    std::uint8_t r = 0, g = 0, b = 0, a = 255;
    constexpr Rgba() = default;
    constexpr Rgba(std::uint8_t rr, std::uint8_t gg, std::uint8_t bb, std::uint8_t aa = 255)
        : r(rr), g(gg), b(bb), a(aa) {}
};

namespace color {
inline constexpr Rgba obsidian     {0x0B, 0x0D, 0x10};  // #0B0D10 background
inline constexpr Rgba gunmetal     {0x16, 0x1A, 0x20};  // #161A20 panel
inline constexpr Rgba titanium     {0x2A, 0x30, 0x3C};  // #2A303C border
inline constexpr Rgba neonCyan     {0x00, 0xF0, 0xFF};  // #00F0FF waveform/meter
inline constexpr Rgba warmAmber    {0xFF, 0x8C, 0x00};  // #FF8C00 transient/pitch
inline constexpr Rgba electricLime {0x00, 0xFF, 0x6A};  // #00FF6A MIDI/LED
inline constexpr Rgba vuAmber      {0xF2, 0xB1, 0x34};  // #F2B134 analog VU face
inline constexpr Rgba softWhite    {0xDC, 0xE6, 0xF0};
inline constexpr Rgba ledGreen     {0x00, 0xFF, 0x6A};
inline constexpr Rgba ledYellow    {0xF5, 0xE0, 0x56};
inline constexpr Rgba ledOrange    {0xFF, 0x9A, 0x33};
inline constexpr Rgba ledRed       {0xFF, 0x3B, 0x3B};
inline constexpr Rgba pianoWhite   {0xE4, 0xE8, 0xEE};
inline constexpr Rgba pianoBlack   {0x14, 0x17, 0x1C};
inline constexpr Rgba chromeHi     {0xC6, 0xCE, 0xDA};
inline constexpr Rgba chromeLo     {0x5E, 0x66, 0x72};
inline constexpr Rgba transparent  {0,0,0,0};
}

// Design-system layout metrics (16:9 canvas).
inline constexpr int kCanvasWidth  = 1920;
inline constexpr int kCanvasHeight = 1080;

inline constexpr std::string_view kBrandLine = "HYBRID ELITE MAFIA  —  RIFFFORGE STUDIO";

} // namespace hem::ui
