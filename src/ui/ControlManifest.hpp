#pragma once

#include <cstdint>
#include <string_view>

namespace hem::ui {

enum class Tab : int {
    ArrangeRiffLab = 0,
    ConsoleMixer   = 1,
    InstrumentForge= 2,
    BeatPianoRoll  = 3,
    AceStepStudio  = 4,
};

enum class SpriteKind : int {
    KnobCap        = 0,
    KnobRingCyan   = 1,
    KnobRingAmber  = 2,
    KnobRingGreen  = 3,
    FaderCapVert   = 4,
    FaderTrackVert = 5,
    SliderCapHoriz = 6,
    SliderTrackH   = 7,
    ToggleUp       = 8,
    ToggleDown     = 9,
    ButtonPlay     = 10,
    ButtonStop     = 11,
    ButtonPause    = 12,
    ButtonRec      = 13,
    ButtonLoop     = 14,
    ButtonMetro    = 15,
    ButtonMute     = 16,
    ButtonSolo     = 17,
    ButtonPhase    = 18,
    StepPad        = 19,
    LedLadderSeg   = 20,
    VuNeedle       = 21,
    PianoWhiteKey  = 22,
    PianoBlackKey  = 23,
    TransientMark  = 24,
    PitchBlob      = 25,
    LaunchButton   = 26,
};

enum class Accent : int { Cyan = 0, Amber = 1, Green = 2, White = 3 };

// Every DSP parameter a control can drive. Each enum value is the stable
// contract between the UI and the engine; new params are appended only.
enum class ParamId : int {
    // Transport / project
    TransportPlay = 0,
    TransportStop = 1,
    TransportPause = 2,
    TransportRecord = 3,
    TransportLoop = 4,
    TransportMetronome = 5,
    TransportTapTempo = 6,
    SessionBpm = 7,
    SessionKey = 8,
    SessionGrid = 9,

    // Project file actions
    FileNew  = 20,
    FileOpen = 21,
    FileSave = 22,
    FileImportStems = 23,
    FileBounceMaster = 24,
    FileExportStems  = 25,

    // ---- Tab 1 Arrange / Riff Lab ----
    RiffRepair_TransientSensitivity = 100,
    RiffRepair_WsolaQuantize        = 101,
    RiffRepair_WsolaSwing           = 102,
    RiffRepair_TdPsolaTune          = 103,
    RiffRepair_WsolaSpeed           = 104,
    RiffRepair_TdPsolaFormantLock   = 105,
    RiffRepair_KeyScaleSnap         = 106,
    RiffRepair_FineTune             = 107,
    RiffRepair_PitchCorrectionAmount= 108,
    RiffRepair_ExtractAudioToMidi   = 109,
    Track_SendA_Reverb              = 120,
    Track_SendB_Delay               = 121,
    Track_MasterFader               = 122,
    Track_Mute                      = 123,
    Track_Solo                      = 124,
    Track_PhaseInvert               = 125,
    Track_RecordArm                 = 132,
    Track_Vst3Slot1                 = 126,
    Track_Vst3Slot2                 = 127,
    Track_Vst3Slot3                 = 128,
    Track_Vst3Slot4                 = 129,
    Track_Vst3Slot5                 = 130,
    Track_Vst3Slot6                 = 131,
    AceStep_LaunchFromTrack         = 140,

    // ---- Tab 2 Console Mixer ----
    Mixer_BankSelect                = 200,
    Mixer_ChannelGain               = 201,
    Mixer_ChannelPan                = 202,
    Mixer_ChannelFader              = 203,
    Mixer_ChannelMute               = 204,
    Mixer_ChannelSolo               = 205,
    Mixer_EqHf                      = 210,
    Mixer_EqHmf                     = 211,
    Mixer_EqLmf                     = 212,
    Mixer_EqLf                      = 213,
    Mixer_AuxSendA                  = 220,
    Mixer_AuxSendB                  = 221,
    Master_StereoWidth              = 230,
    Master_MonitorLevel             = 231,
    Master_Polarity                 = 232,

    // ---- Tab 3 Instrument Forge ----
    OneNote_Attack                  = 300,
    OneNote_Decay                   = 301,
    OneNote_Sustain                 = 302,
    OneNote_Release                 = 303,
    OneNote_FormantShift            = 304,
    OneNote_VelocityTrack           = 305,
    OneNote_RoundRobin              = 306,
    OneNote_MonoPoly                = 307,
    OneNote_RecordInput             = 308,
    OneNote_AutoTrim                = 309,
    OneNote_LoopCrossfade           = 310,
    OneNote_ForgeExportSfz          = 311,
    OneNote_Layer1                  = 312,
    OneNote_Layer2                  = 313,
    OneNote_Layer3                  = 314,
    OneNote_Layer4                  = 315,
    Phys_StringTension              = 330,
    Phys_PickPosition               = 331,
    Phys_BodyResonance              = 332,
    Phys_SubWeight                  = 333,
    Phys_HarmonicDrive              = 334,
    Phys_PitchEnvelope              = 335,
    Phys_ExciterType                = 336,
    Phys_FretBuzz                   = 337,
    Phys_SubSaturation              = 338,
    Phys_GlideTime                  = 339,
    Phys_WoodDamping                = 340,
    Phys_ModePlucked                = 341,
    Phys_ModeBowed                  = 342,
    Phys_Mode808                    = 343,
    Keyboard_OctaveMinus            = 350,
    Keyboard_OctavePlus             = 351,
    Keyboard_Pitch                  = 352,
    Keyboard_Modulation             = 353,
    Keyboard_ChordMode              = 354,
    Keyboard_ScaleLock              = 355,

    // ---- Tab 4 Beat & Piano Roll ----
    Beat_Step                       = 400,  // base id -- offset by (lane*32+step)
    Beat_RowMute                    = 500,
    Beat_RowSolo                    = 501,
    Beat_RowVolume                  = 502,
    Beat_RowPitch                   = 503,
    Beat_Swing                      = 510,
    Beat_VelocityAccent             = 511,
    Beat_RollFlam                   = 512,
    Beat_Probability                = 513,
    Beat_Humanize                   = 514,
    Beat_GenerateCountryTrap        = 515,
    Beat_StepResolution             = 516,
    Beat_PatternLength              = 517,
    Piano_Quantize                  = 520,
    Piano_Strum                     = 521,
    Piano_Humanize                  = 522,
    Piano_Swing                     = 523,
    Piano_Draw                      = 524,
    Piano_Erase                     = 525,
    Piano_Chord                     = 526,
    Piano_Velocity                  = 527,
    Piano_Arpeggiator               = 528,
    Piano_ExtractFromAudio          = 529,

    // ---- Tab 5 ACE-Step Studio ----
    Ace_InferenceSteps              = 600,
    Ace_GuidanceScale               = 601,
    Ace_AudioCoverStrength          = 602,
    Ace_Duration                    = 603,
    Ace_AudioInfluence              = 604,
    Ace_TagCountryTrap              = 610,
    Ace_TagDeeringBanjo             = 611,
    Ace_TagSlideGuitar              = 612,
    Ace_TagFiddle                   = 613,
    Ace_TagSub808                   = 614,
    Ace_TagTrapHats                 = 615,
    Ace_TagNoSnare                  = 616,
    Ace_TagNoPiano                  = 617,
    Ace_TagMaleLeadVocal            = 618,
    Ace_TagNoBackingVocals          = 619,
    Ace_PresetCountryTrap           = 620,
    Ace_PresetInstrumentalOnly      = 621,
    Ace_ClearTags                   = 622,
    Ace_LaunchArrangementTask       = 623,
    Ace_StemBankSelect              = 629,
    Ace_Stem1_Fader                 = 630,
    Ace_Stem1_Import                = 631,
    Ace_Stem2_Fader                 = 632,
    Ace_Stem2_Import                = 633,
    Ace_Stem3_Fader                 = 634,
    Ace_Stem3_Import                = 635,
    Ace_Stem4_Fader                 = 636,
    Ace_Stem4_Import                = 637,
    Ace_Stem5_Fader                 = 638,
    Ace_Stem5_Import                = 639,
    Ace_Stem6_Fader                 = 640,
    Ace_Stem6_Import                = 641,
    Ace_Stem7_Fader                 = 642,
    Ace_Stem7_Import                = 643,
    Ace_Stem8_Fader                 = 644,
    Ace_Stem8_Import                = 645,
    Ace_Stem9_Fader                 = 646,
    Ace_Stem9_Import                = 647,
    Ace_Stem10_Fader                = 648,
    Ace_Stem10_Import               = 649,
    Ace_Stem11_Fader                = 650,
    Ace_Stem11_Import               = 651,
    Ace_Stem12_Fader                = 652,
    Ace_Stem12_Import               = 653,
    Ace_Stem13_Fader                = 654,
    Ace_Stem13_Import               = 655,
    Ace_ImportAllStems              = 656,
};

struct Rect {
    int x = 0, y = 0, w = 0, h = 0;
    bool overlaps(const Rect& o) const noexcept {
        return !(x + w <= o.x || o.x + o.w <= x || y + h <= o.y || o.y + o.h <= y);
    }
    bool insideCanvas() const noexcept;
};

struct ControlDecl {
    Tab              tab;
    std::string_view name;
    Rect             rect;
    SpriteKind       sprite;
    Accent           accent;
    ParamId          param;
};

// All the interactive controls across all 5 tabs. Every entry has a real
// DSP param binding. Verified by forge_verification.
const ControlDecl* controlManifest(std::size_t& countOut) noexcept;

// Helpers.
std::size_t countControlsOnTab(Tab t) noexcept;

} // namespace hem::ui
