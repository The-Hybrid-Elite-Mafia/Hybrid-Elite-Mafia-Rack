#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace hem::vst {

// Public interface for a hosted VST3 plugin slot. The real implementation
// on Windows x64 loads the official Steinberg VST3 SDK and drives native
// DPI-aware editor windows; the slot shape is identical on Linux so the
// mixer, project serializer, and ControlManifest can all be written and
// tested on either platform.
class Vst3Instance {
public:
    virtual ~Vst3Instance() = default;

    virtual const std::string& pluginId() const noexcept = 0;
    virtual void   setBypassed(bool b) noexcept = 0;
    virtual bool   bypassed() const noexcept = 0;
    virtual void   setWetMix(float m) noexcept = 0;
    virtual float  wetMix() const noexcept = 0;

    // Process one interleaved stereo audio block in place.
    virtual void   process(float* interleavedStereo, std::size_t frames) noexcept = 0;

    // Opaque binary state. Round-trips through .hemproj.
    virtual std::vector<std::uint8_t> saveState() const = 0;
    virtual bool restoreState(const std::vector<std::uint8_t>& state) = 0;
};

// Null (passthrough) plugin. Preserves state via its opaque blob so the
// .hemproj serializer's round-trip test can assert equality.
std::unique_ptr<Vst3Instance> makeNullPlugin(std::string pluginId);

// Fixed-size insert chain. The CLAUDE.md spec locks 6 slots per track and
// 6 slots on the master/buses.
class Vst3InsertChain {
public:
    static constexpr int kSlotCount = 6;

    Vst3InsertChain() = default;

    bool  setSlot(int slot, std::unique_ptr<Vst3Instance> plugin);
    Vst3Instance*       at(int slot) noexcept;
    const Vst3Instance* at(int slot) const noexcept;

    void process(float* interleavedStereo, std::size_t frames) noexcept;

    // Count non-empty slots.
    int activeSlots() const noexcept;

private:
    std::unique_ptr<Vst3Instance> slots_[kSlotCount];
};

// Deep-scan model for CLAUDE.md's `C:\Program Files\Common Files\VST3`,
// `C:\Program Files\VST3`, and user folders. On the Linux sandbox the
// scanner simply walks the directory and lists `.vst3` entries without
// loading them.
struct ScannedPlugin {
    std::string id;         // stable identifier for serialization
    std::string name;       // human-facing
    std::string path;       // absolute path on disk
    bool        isInstrument = false;
};

std::vector<ScannedPlugin> scanVst3Folders(const std::vector<std::string>& folders);

} // namespace hem::vst
