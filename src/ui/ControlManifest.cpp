#include "ui/ControlManifest.hpp"
#include "ui/Theme.hpp"

#include <array>
#include <deque>
#include <mutex>
#include <string>
#include <vector>

namespace hem::ui {

bool Rect::insideCanvas() const noexcept {
    return x >= 0 && y >= 0 && w > 0 && h > 0
        && (x + w) <= kCanvasWidth && (y + h) <= kCanvasHeight;
}

namespace {

// Static storage for the string_view names the manifest emits.
// Must be a std::deque: std::vector<std::string> would memmove its SSO
// buffers on reallocate and invalidate every string_view we handed out.
inline std::deque<std::string>& nameStorage() {
    static std::deque<std::string> s;
    return s;
}

std::string_view keepName(std::string s) {
    auto& v = nameStorage();
    v.push_back(std::move(s));
    return std::string_view{v.back()};
}

void addTopStrip(std::vector<ControlDecl>& out, Tab t) {
    out.push_back({t, "Transport.Play",       {460,20,48,48}, SpriteKind::ButtonPlay,   Accent::Green, ParamId::TransportPlay});
    out.push_back({t, "Transport.Stop",       {520,20,48,48}, SpriteKind::ButtonStop,   Accent::White, ParamId::TransportStop});
    out.push_back({t, "Transport.Pause",      {580,20,48,48}, SpriteKind::ButtonPause,  Accent::White, ParamId::TransportPause});
    out.push_back({t, "Transport.Record",     {640,20,48,48}, SpriteKind::ButtonRec,    Accent::Amber, ParamId::TransportRecord});
    out.push_back({t, "Transport.Loop",       {700,20,48,48}, SpriteKind::ButtonLoop,   Accent::Cyan,  ParamId::TransportLoop});
    out.push_back({t, "Transport.Metronome",  {760,20,48,48}, SpriteKind::ButtonMetro,  Accent::Amber, ParamId::TransportMetronome});
    out.push_back({t, "Transport.TapTempo",   {820,20,48,48}, SpriteKind::ButtonMetro,  Accent::Cyan,  ParamId::TransportTapTempo});
    out.push_back({t, "File.New",             {1000,24,80,40}, SpriteKind::ButtonStop,  Accent::White, ParamId::FileNew});
    out.push_back({t, "File.Open",            {1090,24,80,40}, SpriteKind::ButtonStop,  Accent::White, ParamId::FileOpen});
    out.push_back({t, "File.Save",            {1180,24,80,40}, SpriteKind::ButtonStop,  Accent::Green, ParamId::FileSave});
    out.push_back({t, "File.ImportStems",     {1270,24,130,40},SpriteKind::ButtonStop,  Accent::Cyan,  ParamId::FileImportStems});
    out.push_back({t, "File.BounceMaster",    {1410,24,140,40},SpriteKind::ButtonStop,  Accent::Amber, ParamId::FileBounceMaster});
    out.push_back({t, "File.ExportStems",     {1560,24,130,40},SpriteKind::ButtonStop,  Accent::Amber, ParamId::FileExportStems});
}

// ---- Tab 1 ----------------------------------------------------------------

void buildArrangeTab(std::vector<ControlDecl>& out) {
    const Tab t = Tab::ArrangeRiffLab;
    addTopStrip(out, t);

    // Riff Repair knobs (bottom panel, two rows of 5).
    const int baseY = 820;
    const int knobW = 76;
    const int knobH = 76;
    const int gap   = 24;
    const int baseX = 220;
    struct K { ParamId p; const char* n; Accent a; SpriteKind ring; };
    const K row1[] = {
        {ParamId::RiffRepair_TransientSensitivity, "TransientSensitivity", Accent::Amber, SpriteKind::KnobRingAmber},
        {ParamId::RiffRepair_WsolaQuantize,        "WsolaQuantize",        Accent::Cyan,  SpriteKind::KnobRingCyan},
        {ParamId::RiffRepair_WsolaSwing,           "WsolaSwing",           Accent::Cyan,  SpriteKind::KnobRingCyan},
        {ParamId::RiffRepair_WsolaSpeed,           "WsolaSpeed",           Accent::Cyan,  SpriteKind::KnobRingCyan},
        {ParamId::RiffRepair_TdPsolaTune,          "TdPsolaTune",          Accent::Amber, SpriteKind::KnobRingAmber},
    };
    const K row2[] = {
        {ParamId::RiffRepair_TdPsolaFormantLock,   "FormantLock",          Accent::Green, SpriteKind::KnobRingGreen},
        {ParamId::RiffRepair_KeyScaleSnap,         "KeyScaleSnap",         Accent::Green, SpriteKind::KnobRingGreen},
        {ParamId::RiffRepair_FineTune,             "FineTune",             Accent::Amber, SpriteKind::KnobRingAmber},
        {ParamId::RiffRepair_PitchCorrectionAmount,"PitchCorrectionAmt",   Accent::Amber, SpriteKind::KnobRingAmber},
        {ParamId::RiffRepair_ExtractAudioToMidi,   "ExtractAudioToMidi",   Accent::Cyan,  SpriteKind::LaunchButton},
    };
    int x = baseX;
    for (auto& k : row1) {
        out.push_back({t, keepName(std::string("Riff.") + k.n), {x, baseY, knobW, knobH},
                       k.ring, k.a, k.p});
        x += knobW + gap;
    }
    x = baseX;
    for (auto& k : row2) {
        out.push_back({t, keepName(std::string("Riff.") + k.n), {x, baseY + knobH + gap, knobW, knobH},
                       k.ring, k.a, k.p});
        x += knobW + gap;
    }

    // Track inspector (right column).
    const int inspX = 1480;
    int y = 130;
    for (int i = 0; i < 6; ++i) {
        out.push_back({t, keepName("Track.Vst3Slot" + std::to_string(i + 1)),
                       {inspX, y, 400, 36}, SpriteKind::ButtonStop, Accent::Cyan,
                       static_cast<ParamId>(static_cast<int>(ParamId::Track_Vst3Slot1) + i)});
        y += 44;
    }
    y += 20;
    out.push_back({t, "Track.SendA.Reverb",   {inspX,       y, 76, 76}, SpriteKind::KnobRingAmber, Accent::Amber, ParamId::Track_SendA_Reverb});
    out.push_back({t, "Track.SendB.Delay",    {inspX + 100, y, 76, 76}, SpriteKind::KnobRingAmber, Accent::Amber, ParamId::Track_SendB_Delay});
    out.push_back({t, "Track.MasterFader",    {inspX + 300, y, 60, 180}, SpriteKind::FaderCapVert, Accent::Cyan, ParamId::Track_MasterFader});
    out.push_back({t, "Track.Mute",           {inspX + 220, y + 16, 32, 32}, SpriteKind::ButtonMute,  Accent::Amber, ParamId::Track_Mute});
    out.push_back({t, "Track.Solo",           {inspX + 220, y + 56, 32, 32}, SpriteKind::ButtonSolo,  Accent::Cyan,  ParamId::Track_Solo});
    out.push_back({t, "Track.Phase",          {inspX + 220, y + 96, 32, 32}, SpriteKind::ButtonPhase, Accent::White, ParamId::Track_PhaseInvert});
    out.push_back({t, "Ace.LaunchFromTrack",  {inspX,       y + 230, 380, 60}, SpriteKind::LaunchButton, Accent::Amber, ParamId::AceStep_LaunchFromTrack});
}

// ---- Tab 2 Console Mixer --------------------------------------------------

void buildMixerTab(std::vector<ControlDecl>& out) {
    const Tab t = Tab::ConsoleMixer;
    addTopStrip(out, t);

    // 5 bank buttons at the top.
    const char* banks[] = {"CH1-8", "CH9-16", "CH17-24", "CH25-32", "BUS-RET"};
    int bx = 120;
    for (int i = 0; i < 5; ++i) {
        out.push_back({t, keepName(std::string("Mixer.Bank.") + banks[i]),
                       {bx, 110, 110, 36}, SpriteKind::ButtonStop, Accent::Cyan,
                       ParamId::Mixer_BankSelect});
        bx += 120;
    }

    // 8 channel strips (CH1-8 bank by default).
    const int stripY     = 170;
    const int stripW     = 170;
    const int stripGap   = 8;
    const int baseX      = 70;
    for (int ch = 0; ch < 8; ++ch) {
        const int x = baseX + ch * (stripW + stripGap);
        const std::string tag = "Mixer.Ch" + std::to_string(ch + 1) + ".";

        // Gain + Pan knobs
        out.push_back({t, keepName(tag + "Gain"), {x + 20,  stripY,       56, 56}, SpriteKind::KnobRingCyan,  Accent::Cyan,  ParamId::Mixer_ChannelGain});
        out.push_back({t, keepName(tag + "Pan"),  {x + 90,  stripY,       56, 56}, SpriteKind::KnobRingAmber, Accent::Amber, ParamId::Mixer_ChannelPan});

        // 4-band EQ knobs
        out.push_back({t, keepName(tag + "EqHf"),  {x + 20,  stripY + 76,  56, 56}, SpriteKind::KnobRingCyan,  Accent::Cyan,  ParamId::Mixer_EqHf});
        out.push_back({t, keepName(tag + "EqHmf"), {x + 90,  stripY + 76,  56, 56}, SpriteKind::KnobRingAmber, Accent::Amber, ParamId::Mixer_EqHmf});
        out.push_back({t, keepName(tag + "EqLmf"), {x + 20,  stripY + 152, 56, 56}, SpriteKind::KnobRingGreen, Accent::Green, ParamId::Mixer_EqLmf});
        out.push_back({t, keepName(tag + "EqLf"),  {x + 90,  stripY + 152, 56, 56}, SpriteKind::KnobRingAmber, Accent::Amber, ParamId::Mixer_EqLf});

        // Aux sends
        out.push_back({t, keepName(tag + "AuxSendA"), {x + 20,  stripY + 228, 56, 56}, SpriteKind::KnobRingAmber, Accent::Amber, ParamId::Mixer_AuxSendA});
        out.push_back({t, keepName(tag + "AuxSendB"), {x + 90,  stripY + 228, 56, 56}, SpriteKind::KnobRingAmber, Accent::Amber, ParamId::Mixer_AuxSendB});

        // Mute / Solo
        out.push_back({t, keepName(tag + "Mute"),  {x + 20, stripY + 304, 60, 32}, SpriteKind::ButtonMute, Accent::Amber, ParamId::Mixer_ChannelMute});
        out.push_back({t, keepName(tag + "Solo"),  {x + 90, stripY + 304, 60, 32}, SpriteKind::ButtonSolo, Accent::Cyan,  ParamId::Mixer_ChannelSolo});

        // Vertical long-throw fader
        out.push_back({t, keepName(tag + "Fader"), {x + 50, stripY + 348, 70, 250}, SpriteKind::FaderCapVert, Accent::Cyan, ParamId::Mixer_ChannelFader});
    }

    // Master strip (right side).
    out.push_back({Tab::ConsoleMixer, "Master.StereoWidth",  {1700, 180, 76, 76},  SpriteKind::KnobRingCyan,  Accent::Cyan,  ParamId::Master_StereoWidth});
    out.push_back({Tab::ConsoleMixer, "Master.MonitorLevel", {1700, 276, 76, 76},  SpriteKind::KnobRingAmber, Accent::Amber, ParamId::Master_MonitorLevel});
    out.push_back({Tab::ConsoleMixer, "Master.Polarity",     {1700, 372, 76, 36},  SpriteKind::ButtonPhase,   Accent::White, ParamId::Master_Polarity});
}

// ---- Tab 3 Instrument Forge -----------------------------------------------

void buildInstrumentTab(std::vector<ControlDecl>& out) {
    const Tab t = Tab::InstrumentForge;
    addTopStrip(out, t);

    // 1-Note Forger left panel
    const int lx = 60, ly = 190;
    out.push_back({t, "OneNote.RecordInput",   {lx + 440, ly + 120, 160, 44}, SpriteKind::ButtonRec,   Accent::Amber, ParamId::OneNote_RecordInput});
    out.push_back({t, "OneNote.AutoTrim",      {lx + 440, ly + 174, 160, 44}, SpriteKind::ButtonStop,  Accent::Cyan,  ParamId::OneNote_AutoTrim});
    out.push_back({t, "OneNote.LoopCrossfade", {lx + 440, ly + 228, 160, 44}, SpriteKind::ButtonStop,  Accent::Cyan,  ParamId::OneNote_LoopCrossfade});
    // Layer slots stacked in left column (x=60..340) so they don't collide
    // with the Record/Trim/Loop right-column at x=500..660 and also sit
    // ABOVE the ADSR knob row at y=530.
    out.push_back({t, "OneNote.Layer1",        {lx,       ly + 120, 280, 36}, SpriteKind::ButtonStop,  Accent::Cyan,  ParamId::OneNote_Layer1});
    out.push_back({t, "OneNote.Layer2",        {lx,       ly + 160, 280, 36}, SpriteKind::ButtonStop,  Accent::Cyan,  ParamId::OneNote_Layer2});
    out.push_back({t, "OneNote.Layer3",        {lx,       ly + 200, 280, 36}, SpriteKind::ButtonStop,  Accent::White, ParamId::OneNote_Layer3});
    out.push_back({t, "OneNote.Layer4",        {lx,       ly + 240, 280, 36}, SpriteKind::ButtonStop,  Accent::White, ParamId::OneNote_Layer4});

    // ADSR + formant knobs. Pulled up so that the FORGE button finishes
    // above the black-key band (y=720), which the no-overlap gate enforces.
    const int kY = ly + 340;
    struct K { ParamId p; const char* n; Accent a; SpriteKind ring; };
    const K knobs[] = {
        {ParamId::OneNote_Attack,         "Attack",        Accent::Cyan,  SpriteKind::KnobRingCyan},
        {ParamId::OneNote_Decay,          "Decay",         Accent::Cyan,  SpriteKind::KnobRingCyan},
        {ParamId::OneNote_Sustain,        "Sustain",       Accent::Amber, SpriteKind::KnobRingAmber},
        {ParamId::OneNote_Release,        "Release",       Accent::Amber, SpriteKind::KnobRingAmber},
        {ParamId::OneNote_FormantShift,   "FormantShift",  Accent::Amber, SpriteKind::KnobRingAmber},
        {ParamId::OneNote_VelocityTrack,  "VelocityTrack", Accent::Green, SpriteKind::KnobRingGreen},
        {ParamId::OneNote_RoundRobin,     "RoundRobin",    Accent::Green, SpriteKind::KnobRingGreen},
        {ParamId::OneNote_MonoPoly,       "MonoPoly",      Accent::White, SpriteKind::KnobRingGreen},
    };
    int kx = lx;
    for (auto& k : knobs) {
        out.push_back({t, keepName(std::string("OneNote.") + k.n), {kx, kY, 68, 68}, k.ring, k.a, k.p});
        kx += 76;
    }

    out.push_back({t, "OneNote.ForgeExportSfz", {lx, kY + 100, 600, 48}, SpriteKind::LaunchButton, Accent::Amber, ParamId::OneNote_ForgeExportSfz});

    // Physical modeling right panel.
    const int rx = 980;
    out.push_back({t, "Phys.ModePlucked",  {rx,       190, 190, 44}, SpriteKind::ButtonStop, Accent::Cyan,  ParamId::Phys_ModePlucked});
    out.push_back({t, "Phys.ModeBowed",    {rx + 200, 190, 190, 44}, SpriteKind::ButtonStop, Accent::Amber, ParamId::Phys_ModeBowed});
    out.push_back({t, "Phys.Mode808",      {rx + 400, 190, 190, 44}, SpriteKind::ButtonStop, Accent::Green, ParamId::Phys_Mode808});

    const K physRow1[] = {
        {ParamId::Phys_StringTension,   "StringTension", Accent::Cyan,  SpriteKind::KnobRingCyan},
        {ParamId::Phys_PickPosition,    "PickPosition",  Accent::Amber, SpriteKind::KnobRingAmber},
        {ParamId::Phys_BodyResonance,   "BodyResonance", Accent::Green, SpriteKind::KnobRingGreen},
        {ParamId::Phys_FretBuzz,        "FretBuzz",      Accent::Amber, SpriteKind::KnobRingAmber},
        {ParamId::Phys_GlideTime,       "GlideTime",     Accent::Cyan,  SpriteKind::KnobRingCyan},
    };
    const K physRow2[] = {
        {ParamId::Phys_WoodDamping,     "WoodDamping",   Accent::Amber, SpriteKind::KnobRingAmber},
        {ParamId::Phys_SubWeight,       "SubWeight",     Accent::Cyan,  SpriteKind::KnobRingCyan},
        {ParamId::Phys_HarmonicDrive,   "HarmonicDrive", Accent::Amber, SpriteKind::KnobRingAmber},
        {ParamId::Phys_PitchEnvelope,   "PitchEnvelope", Accent::Green, SpriteKind::KnobRingGreen},
        {ParamId::Phys_SubSaturation,   "SubSaturation", Accent::Amber, SpriteKind::KnobRingAmber},
    };
    int px = rx, py = 270;
    for (auto& k : physRow1) {
        out.push_back({t, keepName(std::string("Phys.") + k.n), {px, py, 76, 76}, k.ring, k.a, k.p});
        px += 86;
    }
    px = rx; py = 370;
    for (auto& k : physRow2) {
        out.push_back({t, keepName(std::string("Phys.") + k.n), {px, py, 76, 76}, k.ring, k.a, k.p});
        px += 86;
    }
    out.push_back({t, "Phys.ExciterType", {rx, 470, 180, 44}, SpriteKind::ToggleUp, Accent::Amber, ParamId::Phys_ExciterType});

    // 49-key keyboard (C1..C5). 28 white keys. Black keys sit in their own
    // vertical band ABOVE the whites so the manifest click-target rects are
    // non-overlapping (visual z-stacking happens at render time).
    const int kbYBlack = 720;
    const int kbYWhite = 840;
    const int keyW     = 48;
    const int whiteH   = 160;
    const int blackH   = 118;   // ends exactly at kbYWhite
    int kbX = 220;
    for (int w = 0; w < 28; ++w) {
        out.push_back({t, keepName("Keyboard.White" + std::to_string(w)),
                       {kbX, kbYWhite, keyW - 2, whiteH},
                       SpriteKind::PianoWhiteKey, Accent::White,
                       ParamId::Keyboard_Pitch});
        kbX += keyW;
    }
    // A sparse set of black keys above the white strip.
    const int blackSpots[] = {0, 1, 3, 4, 5, 7, 8, 10, 11, 12, 14, 15, 17, 18, 19, 21, 22, 24, 25, 26};
    int bkX = 220 + 34;
    for (int i : blackSpots) {
        out.push_back({t, keepName("Keyboard.Black" + std::to_string(i)),
                       {bkX + i * keyW, kbYBlack, 30, blackH},
                       SpriteKind::PianoBlackKey, Accent::White,
                       ParamId::Keyboard_Pitch});
    }
    out.push_back({t, "Keyboard.OctaveMinus", {80, kbYWhite,       60, 40}, SpriteKind::ButtonStop,   Accent::White, ParamId::Keyboard_OctaveMinus});
    out.push_back({t, "Keyboard.OctavePlus",  {80, kbYWhite + 48,  60, 40}, SpriteKind::ButtonStop,   Accent::White, ParamId::Keyboard_OctavePlus});
    out.push_back({t, "Keyboard.Pitch.Wheel", {80, kbYWhite + 100, 60, 60}, SpriteKind::FaderCapVert, Accent::Cyan,  ParamId::Keyboard_Pitch});
    out.push_back({t, "Keyboard.Mod.Wheel",   {160,kbYWhite + 100, 60, 60}, SpriteKind::FaderCapVert, Accent::Amber, ParamId::Keyboard_Modulation});
    out.push_back({t, "Keyboard.ChordMode",   {1660, kbYWhite + 40, 180, 36}, SpriteKind::ButtonStop, Accent::Cyan,  ParamId::Keyboard_ChordMode});
    out.push_back({t, "Keyboard.ScaleLock",   {1660, kbYWhite + 90, 180, 36}, SpriteKind::ButtonStop, Accent::Amber, ParamId::Keyboard_ScaleLock});
}

// ---- Tab 4 Beat & Piano Roll ----------------------------------------------

void buildBeatTab(std::vector<ControlDecl>& out) {
    const Tab t = Tab::BeatPianoRoll;
    addTopStrip(out, t);

    // 32-step grid: 5 lanes × 32 steps = 160 pads
    const int gridX = 320, gridY = 190;
    const int padW = 36, padH = 36, padGap = 4;
    for (int lane = 0; lane < 5; ++lane) {
        for (int step = 0; step < 32; ++step) {
            const int x = gridX + step * (padW + padGap) + (step / 4) * 6;
            const int y = gridY + lane * (padH + padGap + 4);
            // Per-step ParamId computed from base + offset.
            out.push_back({t,
                keepName("Beat.L" + std::to_string(lane) + ".S" + std::to_string(step)),
                {x, y, padW, padH}, SpriteKind::StepPad,
                lane == 0 ? Accent::Green :
                lane == 1 ? Accent::Cyan  :
                lane == 2 ? Accent::Amber :
                lane == 3 ? Accent::Amber : Accent::Green,
                static_cast<ParamId>(static_cast<int>(ParamId::Beat_Step) + lane * 32 + step)});
        }
    }

    // Row controls (left of grid): Mute/Solo + Volume/Pitch knobs per lane.
    for (int lane = 0; lane < 5; ++lane) {
        const int y = gridY + lane * (padH + padGap + 4);
        out.push_back({t, keepName("Beat.Row" + std::to_string(lane) + ".Mute"), {60,  y, 36, 32}, SpriteKind::ButtonMute, Accent::Amber, ParamId::Beat_RowMute});
        out.push_back({t, keepName("Beat.Row" + std::to_string(lane) + ".Solo"), {100, y, 36, 32}, SpriteKind::ButtonSolo, Accent::Cyan,  ParamId::Beat_RowSolo});
        out.push_back({t, keepName("Beat.Row" + std::to_string(lane) + ".Vol"),  {160, y, 44, 36}, SpriteKind::KnobRingCyan, Accent::Cyan, ParamId::Beat_RowVolume});
        out.push_back({t, keepName("Beat.Row" + std::to_string(lane) + ".Pitch"),{220, y, 44, 36}, SpriteKind::KnobRingAmber, Accent::Amber, ParamId::Beat_RowPitch});
    }

    // Right-side global knobs / generator buttons.
    const int rx = 1760;
    out.push_back({t, "Beat.VelocityAccent", {rx, 200, 80, 80}, SpriteKind::KnobRingCyan,  Accent::Cyan,  ParamId::Beat_VelocityAccent});
    out.push_back({t, "Beat.RollFlam",       {rx, 290, 80, 80}, SpriteKind::KnobRingAmber, Accent::Amber, ParamId::Beat_RollFlam});
    out.push_back({t, "Beat.Probability",    {rx, 380, 80, 80}, SpriteKind::KnobRingGreen, Accent::Green, ParamId::Beat_Probability});
    out.push_back({t, "Beat.Humanize",       {rx, 470, 80, 80}, SpriteKind::KnobRingAmber, Accent::Amber, ParamId::Beat_Humanize});

    out.push_back({t, "Beat.Swing",          {860,  150, 76, 36}, SpriteKind::KnobRingCyan,  Accent::Cyan,  ParamId::Beat_Swing});
    out.push_back({t, "Beat.StepResolution", {560,  150, 140, 36},SpriteKind::ButtonStop,    Accent::White, ParamId::Beat_StepResolution});
    out.push_back({t, "Beat.PatternLength",  {720,  150, 140, 36},SpriteKind::ButtonStop,    Accent::White, ParamId::Beat_PatternLength});
    out.push_back({t, "Beat.GenCountryTrap", {1020, 150, 300, 36},SpriteKind::LaunchButton,  Accent::Amber, ParamId::Beat_GenerateCountryTrap});

    // Piano roll bottom-panel tools.
    const int py = 720;
    out.push_back({t, "Piano.Draw",       {1480, py,     90, 36}, SpriteKind::ButtonStop, Accent::Cyan,  ParamId::Piano_Draw});
    out.push_back({t, "Piano.Erase",      {1580, py,     90, 36}, SpriteKind::ButtonStop, Accent::White, ParamId::Piano_Erase});
    out.push_back({t, "Piano.Chord",      {1680, py,     90, 36}, SpriteKind::ButtonStop, Accent::Amber, ParamId::Piano_Chord});
    out.push_back({t, "Piano.Velocity",   {1780, py,     100,36}, SpriteKind::ButtonStop, Accent::Cyan,  ParamId::Piano_Velocity});
    out.push_back({t, "Piano.Strum",      {1780, py+46,  120,24}, SpriteKind::SliderTrackH, Accent::Amber, ParamId::Piano_Strum});
    out.push_back({t, "Piano.Humanize",   {1780, py+76,  120,24}, SpriteKind::SliderTrackH, Accent::Amber, ParamId::Piano_Humanize});
    out.push_back({t, "Piano.Swing",      {1780, py+106, 120,24}, SpriteKind::SliderTrackH, Accent::Amber, ParamId::Piano_Swing});
    out.push_back({t, "Piano.Arp",        {1780, py+140, 120,36}, SpriteKind::ButtonStop, Accent::Cyan,  ParamId::Piano_Arpeggiator});
    out.push_back({t, "Piano.Extract",    {1780, py+184, 120,36}, SpriteKind::ButtonStop, Accent::Amber, ParamId::Piano_ExtractFromAudio});
    out.push_back({t, "Piano.Quantize",   {1480, py+46,  90, 36}, SpriteKind::KnobRingAmber, Accent::Amber, ParamId::Piano_Quantize});
}

// ---- Tab 5 ACE-Step Studio ------------------------------------------------

void buildAceTab(std::vector<ControlDecl>& out) {
    const Tab t = Tab::AceStepStudio;
    addTopStrip(out, t);

    // Config knobs
    const int kX = 120, kY = 310;
    struct K { ParamId p; const char* n; Accent a; SpriteKind ring; };
    const K knobs[] = {
        {ParamId::Ace_InferenceSteps,      "InferenceSteps",     Accent::Cyan,  SpriteKind::KnobRingCyan},
        {ParamId::Ace_GuidanceScale,       "GuidanceScale",      Accent::Amber, SpriteKind::KnobRingAmber},
        {ParamId::Ace_AudioCoverStrength,  "AudioCoverStrength", Accent::Amber, SpriteKind::KnobRingAmber},
        {ParamId::Ace_Duration,            "Duration",           Accent::Cyan,  SpriteKind::KnobRingCyan},
    };
    int x = kX;
    for (auto& k : knobs) {
        out.push_back({t, keepName(std::string("Ace.") + k.n), {x, kY, 80, 80}, k.ring, k.a, k.p});
        x += 110;
    }
    out.push_back({t, "Ace.AudioInfluence", {120, 420, 400, 24}, SpriteKind::SliderTrackH, Accent::Green, ParamId::Ace_AudioInfluence});

    // Tag chips
    struct TagCell { ParamId p; const char* n; };
    const TagCell row1[] = {
        {ParamId::Ace_TagCountryTrap,     "CountryTrapCrossover"},
        {ParamId::Ace_TagDeeringBanjo,    "DeeringElectricBanjo"},
        {ParamId::Ace_TagSlideGuitar,     "AcousticSlideGuitar"},
        {ParamId::Ace_TagFiddle,          "Fiddle"},
    };
    const TagCell row2[] = {
        {ParamId::Ace_TagSub808,          "Deep808SubBass"},
        {ParamId::Ace_TagTrapHats,        "TrapHiHats"},
        {ParamId::Ace_TagNoSnare,         "NoSnare"},
        {ParamId::Ace_TagNoPiano,         "NoPiano"},
    };
    const TagCell row3[] = {
        {ParamId::Ace_TagMaleLeadVocal,   "CleanDryCloseMicMaleLeadVocal"},
        {ParamId::Ace_TagNoBackingVocals, "NoBackingVocals"},
    };
    int cx = 120;
    for (auto& c : row1) {
        out.push_back({t, keepName(std::string("Ace.Tag.") + c.n), {cx, 500, 180, 36}, SpriteKind::ButtonStop, Accent::Cyan, c.p});
        cx += 200;
    }
    cx = 120;
    for (auto& c : row2) {
        out.push_back({t, keepName(std::string("Ace.Tag.") + c.n), {cx, 544, 180, 36}, SpriteKind::ButtonStop, Accent::Cyan, c.p});
        cx += 200;
    }
    cx = 120;
    for (auto& c : row3) {
        out.push_back({t, keepName(std::string("Ace.Tag.") + c.n),
                       {cx, 588, c.n == std::string("CleanDryCloseMicMaleLeadVocal") ? 380 : 200, 36},
                       SpriteKind::ButtonStop, Accent::Cyan, c.p});
        cx += c.n == std::string("CleanDryCloseMicMaleLeadVocal") ? 400 : 220;
    }

    out.push_back({t, "Ace.Preset.CountryTrap",      {120, 650, 220, 44}, SpriteKind::ButtonStop,  Accent::Cyan,  ParamId::Ace_PresetCountryTrap});
    out.push_back({t, "Ace.Preset.InstrumentalOnly", {360, 650, 220, 44}, SpriteKind::ButtonStop,  Accent::White, ParamId::Ace_PresetInstrumentalOnly});
    out.push_back({t, "Ace.ClearTags",               {600, 650, 180, 44}, SpriteKind::ButtonStop,  Accent::Amber, ParamId::Ace_ClearTags});
    out.push_back({t, "Ace.LaunchArrangementTask",   {120, 710, 660, 70}, SpriteKind::LaunchButton, Accent::Amber, ParamId::Ace_LaunchArrangementTask});

    // 13-stem bank-switched matrix (right column). Bank selectors at top,
    // bank-1 rows (stems 1-7) in the upper area, bank-2 rows (stems 8-13)
    // stacked below so no rect overlaps. Import-All at the bottom.
    const int sx = 1080;
    out.push_back({t, "Ace.StemBank.Select1to7",
                   {sx,       130, 190, 44}, SpriteKind::ButtonStop, Accent::Cyan,
                   ParamId::Ace_StemBankSelect});
    out.push_back({t, "Ace.StemBank.Select8to13",
                   {sx + 210, 130, 190, 44}, SpriteKind::ButtonStop, Accent::White,
                   ParamId::Ace_StemBankSelect});

    // Bank 1: stems 1..7
    for (int i = 0; i < 7; ++i) {
        const int rowY = 190 + i * 60;
        const ParamId faderPid  = static_cast<ParamId>(static_cast<int>(ParamId::Ace_Stem1_Fader)  + i * 2);
        const ParamId importPid = static_cast<ParamId>(static_cast<int>(ParamId::Ace_Stem1_Import) + i * 2);
        out.push_back({t, keepName("Ace.Stem" + std::to_string(i + 1) + ".Fader"),
                       {sx,       rowY,     240, 24}, SpriteKind::SliderTrackH, Accent::Cyan,  faderPid});
        out.push_back({t, keepName("Ace.Stem" + std::to_string(i + 1) + ".Import"),
                       {sx + 260, rowY - 4, 140, 36}, SpriteKind::ButtonStop,   Accent::Amber, importPid});
    }
    // Bank 2: stems 8..13 (6 rows), stacked below bank 1 so coordinates don't overlap.
    for (int i = 7; i < 13; ++i) {
        const int rowY = 190 + i * 60;
        const ParamId faderPid  = static_cast<ParamId>(static_cast<int>(ParamId::Ace_Stem1_Fader)  + i * 2);
        const ParamId importPid = static_cast<ParamId>(static_cast<int>(ParamId::Ace_Stem1_Import) + i * 2);
        out.push_back({t, keepName("Ace.Stem" + std::to_string(i + 1) + ".Fader"),
                       {sx,       rowY,     240, 24}, SpriteKind::SliderTrackH, Accent::Green, faderPid});
        out.push_back({t, keepName("Ace.Stem" + std::to_string(i + 1) + ".Import"),
                       {sx + 260, rowY - 4, 140, 36}, SpriteKind::ButtonStop,   Accent::Amber, importPid});
    }
    // Final Import-All button.
    out.push_back({t, "Ace.ImportAll13Stems",
                   {sx, 990, 400, 60}, SpriteKind::LaunchButton, Accent::Amber,
                   ParamId::Ace_ImportAllStems});
}

} // namespace

const ControlDecl* controlManifest(std::size_t& countOut) noexcept {
    static std::vector<ControlDecl> table;
    static std::once_flag once;
    std::call_once(once, [] {
        buildArrangeTab   (table);
        buildMixerTab     (table);
        buildInstrumentTab(table);
        buildBeatTab      (table);
        buildAceTab       (table);
    });
    countOut = table.size();
    return table.data();
}

std::size_t countControlsOnTab(Tab t) noexcept {
    std::size_t n = 0;
    const auto* p = controlManifest(n);
    std::size_t cnt = 0;
    for (std::size_t i = 0; i < n; ++i)
        if (p[i].tab == t) ++cnt;
    return cnt;
}

} // namespace hem::ui
