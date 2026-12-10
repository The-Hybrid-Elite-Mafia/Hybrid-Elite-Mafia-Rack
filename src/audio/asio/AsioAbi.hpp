#pragma once

// ---------------------------------------------------------------------------
// ASIO driver binary interface, described independently.
//
// This header is an independent, clean-room description of the binary
// interface (vtable order, struct layouts, constant values) that an ASIO
// sound-card driver exposes to a host program on Windows. It was written
// for Hybrid Elite Mafia -- RiffForge Studio from the publicly known ABI.
// It contains no code from, and is not derived from, the Steinberg ASIO SDK.
// All identifiers are our own. "ASIO" is a trademark of Steinberg Media
// Technologies GmbH and is used here only to name the driver interface we
// talk to.
//
// Everything here must match what a driver DLL was compiled against, bit for
// bit: a wrong vtable slot or struct offset crashes inside the driver. The
// static_asserts at the bottom pin every size and offset.
//
// The same declarations compile on Linux, where there are no ASIO drivers,
// so the host logic and its verification gates run against an in-process
// fake driver with the same layout.
// ---------------------------------------------------------------------------

#include <cstddef>
#include <cstdint>

// Calling conventions. On 64-bit Windows there is only one, so these expand
// to nothing that matters; they are spelled out so a 32-bit build would also
// be right: COM's three base methods are stdcall, the driver's own methods
// use the compiler's default member convention, and the host callbacks are
// plain C (cdecl) functions.
#if defined(_WIN32)
#  define HEM_ASIO_COM_CALL __stdcall
#  define HEM_ASIO_CALLBACK __cdecl
#else
#  define HEM_ASIO_COM_CALL
#  define HEM_ASIO_CALLBACK
#endif

namespace hem::audio {

// The interface uses the Windows C type `long` (32 bits) throughout.
using AsioLong  = std::int32_t;
using AsioULong = std::uint32_t;
using AsioBool  = std::int32_t;    // 0 = false, 1 = true
using AsioError = std::int32_t;
using AsioSampleRate = double;     // IEEE-754 64-bit, in Hz
using AsioSampleType = std::int32_t;

inline constexpr AsioBool kAsioFalse = 0;
inline constexpr AsioBool kAsioTrue  = 1;

// --- Result codes ----------------------------------------------------------
inline constexpr AsioError kAsioOk               = 0;
inline constexpr AsioError kAsioSuccess          = 0x3f4847a0;  // future() only
inline constexpr AsioError kAsioErrNotPresent    = -1000;  // hardware/feature absent
inline constexpr AsioError kAsioErrHwMalfunction = -999;
inline constexpr AsioError kAsioErrInvalidParam  = -998;
inline constexpr AsioError kAsioErrInvalidMode   = -997;
inline constexpr AsioError kAsioErrSpNotAdvancing = -996;
inline constexpr AsioError kAsioErrNoClock       = -995;   // sample rate not available
inline constexpr AsioError kAsioErrNoMemory      = -994;

// --- Native sample formats a channel buffer can use ------------------------
// "MSB" = big-endian, "LSB" = little-endian (every Windows driver).
// The Int32xxNN types hold an NN-bit sample right-aligned in a 32-bit word.
inline constexpr AsioSampleType kAsioSampleInt16MSB   = 0;
inline constexpr AsioSampleType kAsioSampleInt24MSB   = 1;   // 3 bytes packed
inline constexpr AsioSampleType kAsioSampleInt32MSB   = 2;
inline constexpr AsioSampleType kAsioSampleFloat32MSB = 3;
inline constexpr AsioSampleType kAsioSampleFloat64MSB = 4;
inline constexpr AsioSampleType kAsioSampleInt32MSB16 = 8;
inline constexpr AsioSampleType kAsioSampleInt32MSB18 = 9;
inline constexpr AsioSampleType kAsioSampleInt32MSB20 = 10;
inline constexpr AsioSampleType kAsioSampleInt32MSB24 = 11;
inline constexpr AsioSampleType kAsioSampleInt16LSB   = 16;
inline constexpr AsioSampleType kAsioSampleInt24LSB   = 17;  // 3 bytes packed
inline constexpr AsioSampleType kAsioSampleInt32LSB   = 18;
inline constexpr AsioSampleType kAsioSampleFloat32LSB = 19;
inline constexpr AsioSampleType kAsioSampleFloat64LSB = 20;
inline constexpr AsioSampleType kAsioSampleInt32LSB16 = 24;
inline constexpr AsioSampleType kAsioSampleInt32LSB18 = 25;
inline constexpr AsioSampleType kAsioSampleInt32LSB20 = 26;
inline constexpr AsioSampleType kAsioSampleInt32LSB24 = 27;
inline constexpr AsioSampleType kAsioSampleDsdInt8LSB1 = 32;
inline constexpr AsioSampleType kAsioSampleDsdInt8MSB1 = 33;
inline constexpr AsioSampleType kAsioSampleDsdInt8NER8 = 40;

// --- Selectors the driver passes to the host's asioMessage callback --------
inline constexpr AsioLong kAsioSelectorSupported    = 1;  // value = selector being asked about
inline constexpr AsioLong kAsioEngineVersion        = 2;  // host answers the interface version (2)
inline constexpr AsioLong kAsioResetRequest         = 3;  // driver wants a full close + reopen
inline constexpr AsioLong kAsioBufferSizeChange     = 4;  // value = new buffer size
inline constexpr AsioLong kAsioResyncRequest        = 5;  // driver lost sync (dropout)
inline constexpr AsioLong kAsioLatenciesChanged     = 6;  // host should re-read latencies
inline constexpr AsioLong kAsioSupportsTimeInfo     = 7;  // may the driver use bufferSwitchTimeInfo?
inline constexpr AsioLong kAsioSupportsTimeCode     = 8;
inline constexpr AsioLong kAsioMmcCommand           = 9;
inline constexpr AsioLong kAsioSupportsInputMonitor = 10;
inline constexpr AsioLong kAsioSupportsInputGain    = 11;
inline constexpr AsioLong kAsioSupportsInputMeter   = 12;
inline constexpr AsioLong kAsioSupportsOutputGain   = 13;
inline constexpr AsioLong kAsioSupportsOutputMeter  = 14;
inline constexpr AsioLong kAsioOverload             = 15;  // driver detected an overload

// Text buffer sizes the driver assumes the host provides.
inline constexpr std::size_t kAsioDriverNameChars   = 32;
inline constexpr std::size_t kAsioErrorMessageChars = 124;

// All interface structs are laid out with 4-byte packing.
#pragma pack(push, 4)

// 64-bit quantities are passed as two 32-bit halves, high word first.
struct AsioInt64Parts {
    AsioULong hi;
    AsioULong lo;
};
using AsioSamples   = AsioInt64Parts;   // sample count
using AsioTimeStamp = AsioInt64Parts;   // nanoseconds

struct AsioClockSource {
    AsioLong index;
    AsioLong associatedChannel;
    AsioLong associatedGroup;
    AsioBool isCurrentSource;
    char     name[32];
};

struct AsioChannelInfo {
    AsioLong       channel;       // in: channel index
    AsioBool       isInput;       // in: kAsioTrue for an input channel
    AsioBool       isActive;      // out
    AsioLong       channelGroup;  // out
    AsioSampleType type;          // out: one of kAsioSample*
    char           name[32];      // out
};

struct AsioBufferInfo {
    AsioBool isInput;        // in
    AsioLong channelNum;     // in
    void*    buffers[2];     // out: the two halves of the double buffer
};

struct AsioTimeInfo {
    double         speed;
    AsioTimeStamp  systemTime;
    AsioSamples    samplePosition;
    AsioSampleRate sampleRate;
    AsioULong      flags;
    char           reserved[12];
};

struct AsioTimeCode {
    double      speed;
    AsioSamples timeCodeSamples;
    AsioULong   flags;
    char        future[64];
};

struct AsioTime {
    AsioLong     reserved[4];
    AsioTimeInfo timeInfo;
    AsioTimeCode timeCode;
};

// The four entry points the host hands to createBuffers. They carry no user
// pointer, so the host keeps exactly one active device.
struct AsioCallbacks {
    // The driver's real-time thread: half `doubleBufferIndex` (0 or 1) of
    // every channel buffer is ready to be read (inputs) and filled (outputs).
    void (HEM_ASIO_CALLBACK* bufferSwitch)(AsioLong doubleBufferIndex,
                                           AsioBool directProcess);
    void (HEM_ASIO_CALLBACK* sampleRateDidChange)(AsioSampleRate sampleRate);
    AsioLong (HEM_ASIO_CALLBACK* asioMessage)(AsioLong selector, AsioLong value,
                                              void* message, double* opt);
    AsioTime* (HEM_ASIO_CALLBACK* bufferSwitchTimeInfo)(AsioTime* params,
                                                        AsioLong doubleBufferIndex,
                                                        AsioBool directProcess);
};

#pragma pack(pop)

// 128-bit COM identifier, same layout as the Windows GUID.
struct AsioGuid {
    std::uint32_t data1;
    std::uint16_t data2;
    std::uint16_t data3;
    std::uint8_t  data4[8];
};

// The three COM base methods every driver object starts with. Same vtable
// layout as the Windows IUnknown. No virtual destructor on purpose: it would
// add a vtable slot the driver does not have. Objects are destroyed only
// through Release().
struct AsioUnknown {
    virtual std::int32_t  HEM_ASIO_COM_CALL QueryInterface(const AsioGuid& iid,
                                                           void** object) = 0;
    virtual std::uint32_t HEM_ASIO_COM_CALL AddRef() = 0;
    virtual std::uint32_t HEM_ASIO_COM_CALL Release() = 0;

protected:
    ~AsioUnknown() = default;
};

// The driver object. One per installed driver, created through COM with the
// driver's class id used as the interface id. Slot order is the ABI.
struct AsioDriver : AsioUnknown {
    virtual AsioBool  init(void* sysHandle) = 0;                 // kAsioTrue on success
    virtual void      getDriverName(char* name) = 0;             // 32 chars
    virtual AsioLong  getDriverVersion() = 0;
    virtual void      getErrorMessage(char* text) = 0;           // 124 chars
    virtual AsioError start() = 0;
    virtual AsioError stop() = 0;
    virtual AsioError getChannels(AsioLong* numInputs, AsioLong* numOutputs) = 0;
    virtual AsioError getLatencies(AsioLong* inputLatency, AsioLong* outputLatency) = 0;
    virtual AsioError getBufferSize(AsioLong* minSize, AsioLong* maxSize,
                                    AsioLong* preferredSize, AsioLong* granularity) = 0;
    virtual AsioError canSampleRate(AsioSampleRate sampleRate) = 0;
    virtual AsioError getSampleRate(AsioSampleRate* sampleRate) = 0;
    virtual AsioError setSampleRate(AsioSampleRate sampleRate) = 0;
    virtual AsioError getClockSources(AsioClockSource* clocks, AsioLong* numSources) = 0;
    virtual AsioError setClockSource(AsioLong reference) = 0;
    virtual AsioError getSamplePosition(AsioSamples* samplePos, AsioTimeStamp* timeStamp) = 0;
    virtual AsioError getChannelInfo(AsioChannelInfo* info) = 0;
    virtual AsioError createBuffers(AsioBufferInfo* bufferInfos, AsioLong numChannels,
                                    AsioLong bufferSize, AsioCallbacks* callbacks) = 0;
    virtual AsioError disposeBuffers() = 0;
    virtual AsioError controlPanel() = 0;
    virtual AsioError future(AsioLong selector, void* opt) = 0;
    virtual AsioError outputReady() = 0;                         // kAsioOk if supported

protected:
    ~AsioDriver() = default;
};

// --- Layout locks ----------------------------------------------------------
static_assert(sizeof(AsioLong) == 4 && sizeof(AsioBool) == 4 && sizeof(AsioError) == 4);
static_assert(sizeof(AsioSampleRate) == 8);
static_assert(sizeof(AsioInt64Parts) == 8);

static_assert(sizeof(AsioClockSource) == 48);
static_assert(offsetof(AsioClockSource, associatedChannel) == 4);
static_assert(offsetof(AsioClockSource, associatedGroup) == 8);
static_assert(offsetof(AsioClockSource, isCurrentSource) == 12);
static_assert(offsetof(AsioClockSource, name) == 16);

static_assert(sizeof(AsioChannelInfo) == 52);
static_assert(offsetof(AsioChannelInfo, channel) == 0);
static_assert(offsetof(AsioChannelInfo, isInput) == 4);
static_assert(offsetof(AsioChannelInfo, isActive) == 8);
static_assert(offsetof(AsioChannelInfo, channelGroup) == 12);
static_assert(offsetof(AsioChannelInfo, type) == 16);
static_assert(offsetof(AsioChannelInfo, name) == 20);

static_assert(sizeof(AsioTimeInfo) == 48);
static_assert(offsetof(AsioTimeInfo, systemTime) == 8);
static_assert(offsetof(AsioTimeInfo, samplePosition) == 16);
static_assert(offsetof(AsioTimeInfo, sampleRate) == 24);
static_assert(offsetof(AsioTimeInfo, flags) == 32);
static_assert(offsetof(AsioTimeInfo, reserved) == 36);

static_assert(sizeof(AsioTimeCode) == 84);
static_assert(offsetof(AsioTimeCode, timeCodeSamples) == 8);
static_assert(offsetof(AsioTimeCode, flags) == 16);
static_assert(offsetof(AsioTimeCode, future) == 20);

static_assert(sizeof(AsioTime) == 148);
static_assert(offsetof(AsioTime, timeInfo) == 16);
static_assert(offsetof(AsioTime, timeCode) == 64);

static_assert(offsetof(AsioBufferInfo, isInput) == 0);
static_assert(offsetof(AsioBufferInfo, channelNum) == 4);
static_assert(offsetof(AsioBufferInfo, buffers) == 8);
static_assert(sizeof(AsioBufferInfo) == 8 + 2 * sizeof(void*));
static_assert(sizeof(AsioCallbacks) == 4 * sizeof(void*));
static_assert(offsetof(AsioCallbacks, bufferSwitch) == 0);
static_assert(offsetof(AsioCallbacks, sampleRateDidChange) == sizeof(void*));
static_assert(offsetof(AsioCallbacks, asioMessage) == 2 * sizeof(void*));
static_assert(offsetof(AsioCallbacks, bufferSwitchTimeInfo) == 3 * sizeof(void*));

static_assert(sizeof(AsioGuid) == 16);
// One vtable pointer and nothing else: the object layout a COM client sees.
static_assert(sizeof(AsioDriver) == sizeof(void*));

// Slot numbers in the driver vtable (0..2 are the COM base methods). Used
// by the verification gates to prove the declaration order above.
inline constexpr int kAsioVtableSlotInit          = 3;
inline constexpr int kAsioVtableSlotStart         = 7;
inline constexpr int kAsioVtableSlotCreateBuffers = 19;
inline constexpr int kAsioVtableSlotOutputReady   = 23;
inline constexpr int kAsioVtableSlotCount         = 24;

} // namespace hem::audio
