#include "audio/DeviceManager.hpp"

#include "audio/MiniaudioBackend.hpp"
#include "audio/asio/AsioDevice.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <map>
#include <sstream>
#include <system_error>
#include <utility>

namespace hem::audio {

namespace {

// The engine's render entry point in the shape the ASIO device calls.
void renderWithAudioIo(void* user, const float* in, float* outStereo,
                       std::size_t frames) noexcept {
    static_cast<AudioIo*>(user)->process(in, outStereo, frames);
}

constexpr DeviceBackend kPlatformBackend =
#ifdef _WIN32
    DeviceBackend::Wasapi;
#else
    DeviceBackend::System;
#endif

const char* backendKey(DeviceBackend backend) noexcept {
    switch (backend) {
        case DeviceBackend::Wasapi: return "wasapi";
        case DeviceBackend::Asio:   return "asio";
        case DeviceBackend::System: return "system";
        case DeviceBackend::Null:   return "null";
    }
    return "null";
}

bool backendFromKey(const std::string& key, DeviceBackend& backend) noexcept {
    if (key == "wasapi") { backend = DeviceBackend::Wasapi; return true; }
    if (key == "asio")   { backend = DeviceBackend::Asio;   return true; }
    if (key == "system") { backend = DeviceBackend::System; return true; }
    if (key == "null")   { backend = DeviceBackend::Null;   return true; }
    return false;
}

std::string describe(const DeviceSpec& spec) {
    std::string what = deviceBackendLabel(spec.backend);
    const std::string& name = spec.deviceName.empty() ? spec.deviceId : spec.deviceName;
    if (!name.empty()) what += " \"" + name + "\"";
    else               what += " default device";
    return what;
}

// --- A small reader/writer for the flat settings file ----------------------

std::string jsonQuote(const std::string& text) {
    std::string out = "\"";
    for (const char ch : text) {
        const auto c = static_cast<unsigned char>(ch);
        switch (c) {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n";  break;
            case '\r': out += "\\r";  break;
            case '\t': out += "\\t";  break;
            default:
                if (c < 0x20) {
                    char esc[8] = {};
                    std::snprintf(esc, sizeof(esc), "\\u%04x", static_cast<unsigned>(c));
                    out += esc;
                } else {
                    out.push_back(ch);
                }
        }
    }
    out.push_back('"');
    return out;
}

void appendUtf8(std::string& out, unsigned cp) {
    if (cp < 0x80u) {
        out.push_back(static_cast<char>(cp));
    } else if (cp < 0x800u) {
        out.push_back(static_cast<char>(0xC0u | (cp >> 6)));
        out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
    } else if (cp < 0x10000u) {
        out.push_back(static_cast<char>(0xE0u | (cp >> 12)));
        out.push_back(static_cast<char>(0x80u | ((cp >> 6) & 0x3Fu)));
        out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
    } else {
        out.push_back(static_cast<char>(0xF0u | (cp >> 18)));
        out.push_back(static_cast<char>(0x80u | ((cp >> 12) & 0x3Fu)));
        out.push_back(static_cast<char>(0x80u | ((cp >> 6) & 0x3Fu)));
        out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
    }
}

// Parses one JSON object whose values are strings, numbers, true/false or
// null: exactly what saveSpec writes.
class FlatJsonReader {
public:
    explicit FlatJsonReader(const std::string& text) : text_(text) {}

    bool parse(std::map<std::string, std::string>& strings,
               std::map<std::string, double>& numbers) {
        skipSpace();
        if (!take('{')) return false;
        skipSpace();
        if (take('}')) return atEnd();
        for (;;) {
            std::string key;
            skipSpace();
            if (!readString(key)) return false;
            skipSpace();
            if (!take(':')) return false;
            skipSpace();
            if (peek() == '"') {
                std::string value;
                if (!readString(value)) return false;
                strings[key] = std::move(value);
            } else if (matchWord("true")) {
                numbers[key] = 1.0;
            } else if (matchWord("false") || matchWord("null")) {
                numbers[key] = 0.0;
            } else {
                double value = 0.0;
                if (!readNumber(value)) return false;
                numbers[key] = value;
            }
            skipSpace();
            if (take(',')) continue;
            if (take('}')) return atEnd();
            return false;
        }
    }

private:
    char peek() const { return pos_ < text_.size() ? text_[pos_] : '\0'; }
    bool take(char c) {
        if (peek() != c) return false;
        ++pos_;
        return true;
    }
    void skipSpace() {
        while (pos_ < text_.size() &&
               (text_[pos_] == ' ' || text_[pos_] == '\t' ||
                text_[pos_] == '\n' || text_[pos_] == '\r'))
            ++pos_;
    }
    bool atEnd() {
        skipSpace();
        return pos_ == text_.size();
    }
    bool matchWord(const char* word) {
        const std::string w(word);
        if (text_.compare(pos_, w.size(), w) != 0) return false;
        pos_ += w.size();
        return true;
    }
    bool readHex4(unsigned& value) {
        if (pos_ + 4 > text_.size()) return false;
        value = 0;
        for (int i = 0; i < 4; ++i) {
            const char c = text_[pos_++];
            value <<= 4;
            if (c >= '0' && c <= '9')      value |= static_cast<unsigned>(c - '0');
            else if (c >= 'a' && c <= 'f') value |= static_cast<unsigned>(c - 'a' + 10);
            else if (c >= 'A' && c <= 'F') value |= static_cast<unsigned>(c - 'A' + 10);
            else return false;
        }
        return true;
    }
    bool readString(std::string& out) {
        if (!take('"')) return false;
        while (pos_ < text_.size()) {
            const char c = text_[pos_++];
            if (c == '"') return true;
            if (c != '\\') {
                out.push_back(c);
                continue;
            }
            if (pos_ >= text_.size()) return false;
            const char e = text_[pos_++];
            switch (e) {
                case '"':  out.push_back('"');  break;
                case '\\': out.push_back('\\'); break;
                case '/':  out.push_back('/');  break;
                case 'b':  out.push_back('\b'); break;
                case 'f':  out.push_back('\f'); break;
                case 'n':  out.push_back('\n'); break;
                case 'r':  out.push_back('\r'); break;
                case 't':  out.push_back('\t'); break;
                case 'u': {
                    unsigned cp = 0;
                    if (!readHex4(cp)) return false;
                    if (cp >= 0xD800u && cp <= 0xDBFFu &&
                        text_.compare(pos_, 2, "\\u") == 0) {
                        pos_ += 2;
                        unsigned lo = 0;
                        if (!readHex4(lo)) return false;
                        if (lo < 0xDC00u || lo > 0xDFFFu) return false;
                        cp = 0x10000u + ((cp - 0xD800u) << 10) + (lo - 0xDC00u);
                    }
                    appendUtf8(out, cp);
                    break;
                }
                default: return false;
            }
        }
        return false;   // no closing quote
    }
    bool readNumber(double& value) {
        const std::size_t start = pos_;
        while (pos_ < text_.size()) {
            const char c = text_[pos_];
            if ((c >= '0' && c <= '9') || c == '-' || c == '+' || c == '.' ||
                c == 'e' || c == 'E')
                ++pos_;
            else
                break;
        }
        if (pos_ == start) return false;
        try {
            std::size_t used = 0;
            const std::string token = text_.substr(start, pos_ - start);
            value = std::stod(token, &used);
            return used == token.size() && std::isfinite(value);
        } catch (...) {
            return false;
        }
    }

    const std::string& text_;
    std::size_t        pos_ = 0;
};

// A path as text for messages; never throws on odd characters.
std::string pathText(const std::filesystem::path& p) {
    try {
        return p.string();
    } catch (...) {
        return kAudioDeviceSettingsFile;
    }
}

int intField(const std::map<std::string, double>& numbers, const char* key,
             int fallback, int lo, int hi) {
    const auto it = numbers.find(key);
    if (it == numbers.end()) return fallback;
    const double v = std::round(it->second);
    if (v < static_cast<double>(lo) || v > static_cast<double>(hi)) return fallback;
    return static_cast<int>(v);
}

std::string textField(const std::map<std::string, std::string>& strings, const char* key) {
    const auto it = strings.find(key);
    return it == strings.end() ? std::string() : it->second;
}

} // namespace

const char* deviceBackendLabel(DeviceBackend backend) noexcept {
    switch (backend) {
        case DeviceBackend::Wasapi: return "WASAPI";
        case DeviceBackend::Asio:   return "ASIO";
        case DeviceBackend::System: return "System audio";
        case DeviceBackend::Null:   return "No sound device (silent)";
    }
    return "Unknown";
}

struct DeviceManager::Impl {
    explicit Impl(AudioIo& io) : miniaudio(io) {}

    AsioDriverProvider asioProvider = systemAsioDriverProvider();
    MiniaudioBackend   miniaudio;
    AsioDevice         asio;
    bool               asioOpen = false;
};

DeviceManager::DeviceManager(AudioIo& io) : io_(io), impl_(std::make_unique<Impl>(io)) {}

DeviceManager::~DeviceManager() { close(); }

void DeviceManager::setAsioProvider(AsioDriverProvider provider) {
    impl_->asioProvider = std::move(provider);
}

// --- Listing ----------------------------------------------------------------

namespace {

std::vector<AsioDriverEntry> safeAsioList(const AsioDriverProvider& provider) {
    if (!provider.list) return {};
    try {
        return provider.list();
    } catch (...) {
        return {};
    }
}

std::vector<DeviceEntry> listSide(const AsioDriverProvider& provider, bool outputs) {
    std::vector<DeviceEntry> entries;

    MiniaudioDeviceList system;
    std::string         ignored;
    if (MiniaudioBackend::enumerate(MiniaudioBackendKind::System, system, ignored)) {
        for (const MiniaudioDeviceInfo& d : outputs ? system.outputs : system.inputs) {
            DeviceEntry e;
            e.backend           = kPlatformBackend;
            e.id                = d.id;
            e.name              = d.name;
            e.isDefault         = d.isDefault;
            e.supportsExclusive = (kPlatformBackend == DeviceBackend::Wasapi);
            e.supportsOutput    = outputs;
            e.supportsInput     = !outputs;
            entries.push_back(std::move(e));
        }
    }

    for (const AsioDriverEntry& driver : safeAsioList(provider)) {
        DeviceEntry e;
        e.backend        = DeviceBackend::Asio;
        e.id             = driver.name;
        e.name           = driver.description.empty() ? driver.name : driver.description;
        e.supportsOutput = true;
        e.supportsInput  = true;
        entries.push_back(std::move(e));
    }

    DeviceEntry silent;
    silent.backend        = DeviceBackend::Null;
    silent.id             = "null";
    silent.name           = deviceBackendLabel(DeviceBackend::Null);
    silent.supportsOutput = outputs;
    silent.supportsInput  = !outputs;
    entries.push_back(std::move(silent));
    return entries;
}

} // namespace

std::vector<DeviceEntry> DeviceManager::listOutputDevices() const {
    return listSide(impl_->asioProvider, true);
}

std::vector<DeviceEntry> DeviceManager::listInputDevices() const {
    return listSide(impl_->asioProvider, false);
}

DeviceSpec DeviceManager::specFor(const DeviceEntry& output) {
    DeviceSpec spec;
    spec.backend    = output.backend;
    spec.deviceName = output.name;
    // The null device and a system default are opened without an id.
    if (output.backend != DeviceBackend::Null) spec.deviceId = output.id;
    return spec;
}

DeviceSpec DeviceManager::defaultSpec() {
    DeviceSpec spec;
    spec.backend = kPlatformBackend;
    return spec;
}

DeviceSpec DeviceManager::nullSpec() {
    DeviceSpec spec;
    spec.backend    = DeviceBackend::Null;
    spec.deviceName = deviceBackendLabel(DeviceBackend::Null);
    return spec;
}

// --- Opening ----------------------------------------------------------------

bool DeviceManager::isOpen() const noexcept {
    return impl_->asioOpen || impl_->miniaudio.isOpen();
}

void DeviceManager::close() {
    if (impl_->asioOpen) {
        impl_->asio.close();
        impl_->asioOpen = false;
    }
    impl_->miniaudio.stop();
    const DeviceSpec kept = report_.spec;
    report_      = DeviceReport{};
    report_.spec = kept;
}

DeviceReport DeviceManager::open(const DeviceSpec& spec) {
    close();
    lastSpec_     = spec;
    haveLastSpec_ = true;

    DeviceReport report;
    report.spec = spec;
    const int engineRate = static_cast<int>(std::lround(io_.sampleRate()));
    const auto finish = [&]() -> DeviceReport {
        report_ = report;
        return report;
    };

    if (spec.sampleRate != 0 && spec.sampleRate != engineRate) {
        report.error = "This project's audio engine runs at " + std::to_string(engineRate) +
                       " Hz, so the device cannot be opened at " +
                       std::to_string(spec.sampleRate) + " Hz.";
        return finish();
    }

    if (spec.backend == DeviceBackend::Asio) {
        const std::vector<AsioDriverEntry> drivers = safeAsioList(impl_->asioProvider);
        const auto it = std::find_if(drivers.begin(), drivers.end(),
            [&](const AsioDriverEntry& e) { return e.name == spec.deviceId; });
        if (it == drivers.end()) {
            report.error = "The ASIO driver \"" + spec.deviceId + "\" is not installed on "
                           "this computer.";
            return finish();
        }
        std::string        createError;
        AsioDriverInstance instance;
        if (impl_->asioProvider.create) instance = impl_->asioProvider.create(*it, createError);
        if (!instance.driver) {
            report.error = createError.empty()
                ? "The ASIO driver \"" + spec.deviceId + "\" could not be loaded."
                : createError;
            return finish();
        }

        AsioOpenParams params;
        params.sampleRate          = io_.sampleRate();
        params.bufferFrames        = spec.bufferFrames;
        params.inputChannels       = spec.inputChannels;
        params.inputChannelOffset  = spec.inputChannelOffset;
        params.outputChannelOffset = spec.outputChannelOffset;
        params.sysHandle = windowHandle_ ? windowHandle_ : defaultAsioSysHandle();

        if (!impl_->asio.open(std::move(instance), params, &renderWithAudioIo, &io_)) {
            report.error = impl_->asio.lastError();
            return finish();
        }
        const AsioDeviceInfo& info = impl_->asio.info();
        // Tell the engine how many input channels it will be handed before
        // the first buffer arrives.
        io_.setInputChannels(info.inputChannels);
        if (!impl_->asio.start()) {
            report.error = impl_->asio.lastError();
            impl_->asio.close();
            return finish();
        }
        impl_->asioOpen = true;

        report.ok               = true;
        report.backendName      = "ASIO";
        report.deviceName       = info.driverName.empty() ? spec.deviceId : info.driverName;
        report.inputDeviceName  = info.inputChannels > 0 ? report.deviceName : std::string();
        report.sampleRate       = engineRate;
        report.deviceSampleRate = static_cast<int>(std::lround(info.sampleRate));
        report.bufferFrames     = info.bufferFrames;
        report.inputChannels    = info.inputChannels;
        report.outputChannels   = info.outputChannels;
        report.deviceInputChannels  = info.numInputs;
        report.deviceOutputChannels = info.numOutputs;
        report.inputLatencyFrames   = info.inputLatencyFrames;
        report.outputLatencyFrames  = info.outputLatencyFrames;
        report.latencyReportedByDriver = true;
        report.message = info.note;
        return finish();
    }

    // Everything else goes through miniaudio.
    MiniaudioOpenParams params;
    switch (spec.backend) {
        case DeviceBackend::Null:
            params.kind = MiniaudioBackendKind::Null;
            break;
        case DeviceBackend::Wasapi:
#ifndef _WIN32
            report.error = "WASAPI devices exist only on Windows.";
            return finish();
#else
            params.kind = MiniaudioBackendKind::System;
            break;
#endif
        case DeviceBackend::System:
        case DeviceBackend::Asio:
        default:
            params.kind = MiniaudioBackendKind::System;
            break;
    }
    if (spec.backend != DeviceBackend::Null) {
        params.outputId = spec.deviceId;
        params.inputId  = spec.inputDeviceId;
    }
    params.shareMode = (spec.shareMode == DeviceShareMode::Exclusive)
                     ? MiniaudioShareMode::Exclusive : MiniaudioShareMode::Shared;
    params.bufferFrames        = spec.bufferFrames;
    params.inputChannels       = spec.inputChannels;
    params.inputChannelOffset  = spec.inputChannelOffset;
    params.outputChannelOffset = spec.outputChannelOffset;

    if (!impl_->miniaudio.open(params)) {
        report.error = impl_->miniaudio.lastError();
        return finish();
    }
    const MiniaudioOpenInfo& info = impl_->miniaudio.info();
    report.ok               = true;
    report.backendName      = info.backendName;
    report.deviceName       = info.outputName;
    report.inputDeviceName  = info.inputName;
    report.exclusive        = info.exclusive;
    report.sampleRate       = static_cast<int>(std::lround(info.sampleRate));
    report.deviceSampleRate = static_cast<int>(std::lround(info.deviceSampleRate));
    report.bufferFrames     = info.bufferFrames;
    report.inputChannels    = info.inputChannels;
    report.outputChannels   = info.outputChannels;
    report.deviceInputChannels  = info.deviceInputChannels;
    report.deviceOutputChannels = info.deviceOutputChannels;
    report.inputLatencyFrames   = info.inputLatencyFrames;
    report.outputLatencyFrames  = info.outputLatencyFrames;
    report.latencyReportedByDriver = false;
    report.message = info.note;
    return finish();
}

DeviceReport DeviceManager::openSavedOrDefault(const std::filesystem::path& folder) {
    DeviceSpec  saved;
    std::string loadError;
    const bool  haveSaved = loadSpec(folder, saved, loadError);

    std::string why;
    if (haveSaved) {
        DeviceReport report = open(saved);
        if (report.ok) return report;
        why = "The saved audio device (" + describe(saved) + ") could not be opened: " +
              report.error + " ";
    } else {
        why = "No saved audio device was found. ";
    }

    DeviceReport report = open(defaultSpec());
    if (report.ok) {
        report.message = why + "Using the default " +
                         deviceBackendLabel(kPlatformBackend) + " device" +
                         (report.deviceName.empty() ? std::string()
                                                    : " (" + report.deviceName + ")") +
                         " in shared mode instead. " + report.message;
    } else {
        const std::string defaultError = report.error;
        report = open(nullSpec());
        const std::string lead = why + "The default sound device could not be opened either (" +
                                 defaultError + ") ";
        if (report.ok) {
            report.message = lead + "Running silent with no sound device. " + report.message;
        } else {
            report.error = lead + report.error;
        }
    }
    report.usedFallback = haveSaved;
    report_ = report;
    return report;
}

DeviceReport DeviceManager::reopen() {
    if (!haveLastSpec_) {
        DeviceReport report;
        report.error = "No audio device has been opened yet.";
        return report;
    }
    DeviceSpec spec = lastSpec_;
    if (impl_->asioOpen) {
        // The driver asked for the restart: take the buffer size it
        // announced, or whatever it now prefers.
        spec.bufferFrames = std::max(0, impl_->asio.announcedBufferFrames());
    }
    return open(spec);
}

// --- While running ----------------------------------------------------------

bool DeviceManager::pollReopenRequest() noexcept {
    if (impl_->asioOpen) return impl_->asio.consumeReopenRequest();
    if (impl_->miniaudio.isOpen()) return impl_->miniaudio.consumeDeviceLost();
    return false;
}

bool DeviceManager::pollLatencyChange() {
    if (!impl_->asioOpen || !impl_->asio.consumeLatencyChange()) return false;
    impl_->asio.refreshLatencies();
    report_.inputLatencyFrames  = impl_->asio.info().inputLatencyFrames;
    report_.outputLatencyFrames = impl_->asio.info().outputLatencyFrames;
    return true;
}

std::uint64_t DeviceManager::xrunCount() const noexcept {
    return impl_->asioOpen ? impl_->asio.xrunCount() : 0;
}

bool DeviceManager::showAsioControlPanel() {
    return impl_->asioOpen && impl_->asio.showControlPanel();
}

// --- Settings file ----------------------------------------------------------

bool DeviceManager::saveSpec(const std::filesystem::path& folder, const DeviceSpec& spec,
                             std::string& error) {
    std::error_code ec;
    if (!folder.empty()) std::filesystem::create_directories(folder, ec);

    std::ostringstream text;
    text << "{\n"
         << "  \"version\": 1,\n"
         << "  \"backend\": " << jsonQuote(backendKey(spec.backend)) << ",\n"
         << "  \"device_id\": " << jsonQuote(spec.deviceId) << ",\n"
         << "  \"device_name\": " << jsonQuote(spec.deviceName) << ",\n"
         << "  \"input_device_id\": " << jsonQuote(spec.inputDeviceId) << ",\n"
         << "  \"input_device_name\": " << jsonQuote(spec.inputDeviceName) << ",\n"
         << "  \"share_mode\": "
         << jsonQuote(spec.shareMode == DeviceShareMode::Exclusive ? "exclusive" : "shared")
         << ",\n"
         << "  \"sample_rate\": " << spec.sampleRate << ",\n"
         << "  \"buffer_frames\": " << spec.bufferFrames << ",\n"
         << "  \"input_channels\": " << spec.inputChannels << ",\n"
         << "  \"input_channel_offset\": " << spec.inputChannelOffset << ",\n"
         << "  \"output_channel_offset\": " << spec.outputChannelOffset << "\n"
         << "}\n";

    const std::filesystem::path file = folder / kAudioDeviceSettingsFile;
    std::ofstream out(file, std::ios::binary | std::ios::trunc);
    if (!out) {
        error = "The audio device settings could not be saved (cannot write " +
                pathText(file) + ").";
        return false;
    }
    const std::string body = text.str();
    out.write(body.data(), static_cast<std::streamsize>(body.size()));
    out.flush();
    if (!out) {
        error = "The audio device settings could not be saved (write to " +
                pathText(file) + " failed).";
        return false;
    }
    return true;
}

bool DeviceManager::loadSpec(const std::filesystem::path& folder, DeviceSpec& spec,
                             std::string& error) {
    const std::filesystem::path file = folder / kAudioDeviceSettingsFile;
    std::ifstream in(file, std::ios::binary);
    if (!in) {
        error = "No saved audio device (" + pathText(file) + " does not exist).";
        return false;
    }
    std::ostringstream buffer;
    buffer << in.rdbuf();
    const std::string text = buffer.str();

    std::map<std::string, std::string> strings;
    std::map<std::string, double>      numbers;
    FlatJsonReader reader(text);
    if (!reader.parse(strings, numbers)) {
        error = "The saved audio device settings are damaged (" + pathText(file) + ").";
        return false;
    }
    DeviceSpec loaded;
    if (!backendFromKey(textField(strings, "backend"), loaded.backend)) {
        error = "The saved audio device settings name an unknown kind of device (" +
                pathText(file) + ").";
        return false;
    }
    loaded.deviceId        = textField(strings, "device_id");
    loaded.deviceName      = textField(strings, "device_name");
    loaded.inputDeviceId   = textField(strings, "input_device_id");
    loaded.inputDeviceName = textField(strings, "input_device_name");
    loaded.shareMode = textField(strings, "share_mode") == "exclusive"
                     ? DeviceShareMode::Exclusive : DeviceShareMode::Shared;
    loaded.sampleRate          = intField(numbers, "sample_rate", 0, 0, 768000);
    loaded.bufferFrames        = intField(numbers, "buffer_frames", 0, 0, 1 << 20);
    loaded.inputChannels       = intField(numbers, "input_channels", 2, 0, 2);
    loaded.inputChannelOffset  = intField(numbers, "input_channel_offset", 0, 0, 4096);
    loaded.outputChannelOffset = intField(numbers, "output_channel_offset", 0, 0, 4096);
    spec = std::move(loaded);
    return true;
}

} // namespace hem::audio
