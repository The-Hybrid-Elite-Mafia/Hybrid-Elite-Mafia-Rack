#include "vst/Vst3Host.hpp"

#include <algorithm>
#include <filesystem>
#include <utility>

namespace hem::vst {

namespace {

class NullPlugin final : public Vst3Instance {
public:
    explicit NullPlugin(std::string id) : id_(std::move(id)) {}

    const std::string& pluginId() const noexcept override { return id_; }

    void   setBypassed(bool b) noexcept override { bypassed_ = b; }
    bool   bypassed() const noexcept override    { return bypassed_; }
    void   setWetMix(float m) noexcept override  { wet_ = std::clamp(m, 0.0f, 1.0f); }
    float  wetMix() const noexcept override      { return wet_; }

    void   process(float* interleavedStereo, std::size_t frames) noexcept override {
        if (bypassed_) return;
        // Null plugin: perfect passthrough when wet=1. Scale output by wet mix.
        if (wet_ == 1.0f) return;
        for (std::size_t i = 0; i < frames * 2; ++i)
            interleavedStereo[i] *= wet_;
    }

    std::vector<std::uint8_t> saveState() const override {
        return state_;
    }

    bool restoreState(const std::vector<std::uint8_t>& state) override {
        state_ = state;
        return true;
    }

private:
    std::string               id_;
    bool                      bypassed_ = false;
    float                     wet_      = 1.0f;
    std::vector<std::uint8_t> state_{};
};

} // namespace

std::unique_ptr<Vst3Instance> makeNullPlugin(std::string pluginId) {
    return std::make_unique<NullPlugin>(std::move(pluginId));
}

bool Vst3InsertChain::setSlot(int slot, std::unique_ptr<Vst3Instance> plugin) {
    if (slot < 0 || slot >= kSlotCount) return false;
    slots_[slot] = std::move(plugin);
    return true;
}

Vst3Instance*       Vst3InsertChain::at(int slot) noexcept {
    if (slot < 0 || slot >= kSlotCount) return nullptr;
    return slots_[slot].get();
}
const Vst3Instance* Vst3InsertChain::at(int slot) const noexcept {
    if (slot < 0 || slot >= kSlotCount) return nullptr;
    return slots_[slot].get();
}

void Vst3InsertChain::process(float* interleavedStereo, std::size_t frames) noexcept {
    for (int i = 0; i < kSlotCount; ++i) {
        if (slots_[i]) slots_[i]->process(interleavedStereo, frames);
    }
}

int Vst3InsertChain::activeSlots() const noexcept {
    int n = 0;
    for (int i = 0; i < kSlotCount; ++i) if (slots_[i]) ++n;
    return n;
}

std::vector<ScannedPlugin> scanVst3Folders(const std::vector<std::string>& folders) {
    std::vector<ScannedPlugin> out;
    for (const auto& folder : folders) {
        std::error_code ec;
        if (!std::filesystem::exists(folder, ec)) continue;
        for (const auto& entry :
                std::filesystem::recursive_directory_iterator(
                    folder, std::filesystem::directory_options::skip_permission_denied, ec)) {
            if (ec) break;
            if (!entry.is_regular_file() && !entry.is_directory()) continue;
            const auto p = entry.path();
            if (p.extension() == ".vst3") {
                ScannedPlugin s{};
                s.path         = p.string();
                s.name         = p.stem().string();
                s.id           = "disk:" + s.name;
                s.isInstrument = s.name.find("Instrument") != std::string::npos
                              || s.name.find("VSTi")       != std::string::npos
                              || s.name.find("Forge")      != std::string::npos;
                out.push_back(std::move(s));
            }
        }
    }
    return out;
}

} // namespace hem::vst
