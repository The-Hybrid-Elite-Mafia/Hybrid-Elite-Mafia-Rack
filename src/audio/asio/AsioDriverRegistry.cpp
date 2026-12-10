#include "audio/asio/AsioDriverRegistry.hpp"

#ifdef _WIN32
#  ifndef WIN32_LEAN_AND_MEAN
#    define WIN32_LEAN_AND_MEAN
#  endif
#  ifndef NOMINMAX
#    define NOMINMAX
#  endif
#  include <windows.h>
#  include <objbase.h>

#  include <cstdio>
#  include <memory>
#endif

namespace hem::audio {

#ifdef _WIN32

namespace {

// Drivers are registered per bitness; look where drivers this process can
// actually load are listed.
#  ifdef _WIN64
constexpr REGSAM kRegistryView = KEY_WOW64_64KEY;
#  else
constexpr REGSAM kRegistryView = KEY_WOW64_32KEY;
#  endif

std::string toUtf8(const std::wstring& wide) {
    if (wide.empty()) return {};
    const int bytes = WideCharToMultiByte(CP_UTF8, 0, wide.c_str(),
                                          static_cast<int>(wide.size()),
                                          nullptr, 0, nullptr, nullptr);
    if (bytes <= 0) return {};
    std::string out(static_cast<std::size_t>(bytes), '\0');
    WideCharToMultiByte(CP_UTF8, 0, wide.c_str(), static_cast<int>(wide.size()),
                        out.data(), bytes, nullptr, nullptr);
    return out;
}

std::wstring toWide(const std::string& utf8) {
    if (utf8.empty()) return {};
    const int chars = MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(),
                                          static_cast<int>(utf8.size()), nullptr, 0);
    if (chars <= 0) return {};
    std::wstring out(static_cast<std::size_t>(chars), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), static_cast<int>(utf8.size()),
                        out.data(), chars);
    return out;
}

// A text value of a registry key; empty if missing or not text.
std::wstring readRegistryText(HKEY key, const wchar_t* valueName) {
    wchar_t buffer[512] = {};
    DWORD   type  = 0;
    // Leave the last character untouched so the text is always terminated.
    DWORD   bytes = static_cast<DWORD>(sizeof(buffer) - sizeof(wchar_t));
    const LSTATUS rc = RegQueryValueExW(key, valueName, nullptr, &type,
                                        reinterpret_cast<LPBYTE>(buffer), &bytes);
    if (rc != ERROR_SUCCESS || (type != REG_SZ && type != REG_EXPAND_SZ)) return {};
    return std::wstring(buffer);
}

// Keeps COM initialised on the creating thread for as long as the driver
// object lives. Destroyed on that same thread, after the driver's Release.
class ComApartment {
public:
    ComApartment() noexcept {
        const HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        // S_OK and S_FALSE both need a matching CoUninitialize. If the
        // thread already runs a different COM mode (RPC_E_CHANGED_MODE),
        // COM is usable as it is and must not be uninitialised by us.
        owns_ = SUCCEEDED(hr);
    }
    ~ComApartment() {
        if (owns_) CoUninitialize();
    }
    ComApartment(const ComApartment&)            = delete;
    ComApartment& operator=(const ComApartment&) = delete;

private:
    bool owns_ = false;
};

} // namespace

std::vector<AsioDriverEntry> listSystemAsioDrivers() {
    std::vector<AsioDriverEntry> drivers;

    HKEY root = nullptr;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\ASIO", 0,
                      KEY_READ | kRegistryView, &root) != ERROR_SUCCESS) {
        return drivers;   // no ASIO driver has ever been installed
    }

    for (DWORD index = 0;; ++index) {
        wchar_t keyName[256] = {};
        DWORD   keyChars = static_cast<DWORD>(sizeof(keyName) / sizeof(keyName[0]));
        const LSTATUS rc = RegEnumKeyExW(root, index, keyName, &keyChars,
                                         nullptr, nullptr, nullptr, nullptr);
        if (rc == ERROR_MORE_DATA) continue;      // absurdly long name: skip it
        if (rc != ERROR_SUCCESS) break;           // ERROR_NO_MORE_ITEMS or a real error

        HKEY sub = nullptr;
        if (RegOpenKeyExW(root, keyName, 0, KEY_READ | kRegistryView, &sub) != ERROR_SUCCESS)
            continue;
        const std::wstring clsidText   = readRegistryText(sub, L"CLSID");
        const std::wstring description = readRegistryText(sub, L"Description");
        RegCloseKey(sub);

        CLSID clsid{};
        if (clsidText.empty() || FAILED(CLSIDFromString(clsidText.c_str(), &clsid)))
            continue;   // a broken registration cannot be opened

        AsioDriverEntry entry;
        entry.name        = toUtf8(std::wstring(keyName));
        entry.clsid       = toUtf8(clsidText);
        entry.description = toUtf8(description);
        if (!entry.name.empty()) drivers.push_back(std::move(entry));
    }

    RegCloseKey(root);
    return drivers;
}

AsioDriverInstance createSystemAsioDriver(const AsioDriverEntry& entry, std::string& error) {
    AsioDriverInstance instance;

    CLSID clsid{};
    const std::wstring clsidText = toWide(entry.clsid);
    if (clsidText.empty() || FAILED(CLSIDFromString(clsidText.c_str(), &clsid))) {
        error = "The ASIO driver \"" + entry.name +
                "\" is not registered correctly in Windows. Reinstall its driver.";
        return instance;
    }

    auto apartment = std::make_shared<ComApartment>();

    // An ASIO driver uses its class id as its interface id too.
    void* raw = nullptr;
    const HRESULT hr = CoCreateInstance(clsid, nullptr, CLSCTX_INPROC_SERVER, clsid, &raw);
    if (FAILED(hr) || raw == nullptr) {
        char code[16] = {};
        std::snprintf(code, sizeof(code), "0x%08lX", static_cast<unsigned long>(hr));
        error = "Windows could not load the ASIO driver \"" + entry.name + "\" (error " +
                code + "). Make sure the 64-bit version of the driver is installed.";
        return instance;   // `apartment` goes out of scope: COM balance is kept
    }

    instance.driver    = static_cast<AsioDriver*>(raw);
    instance.keepAlive = std::move(apartment);
    return instance;
}

void* defaultAsioSysHandle() { return static_cast<void*>(GetDesktopWindow()); }

#else   // not Windows: there are no ASIO drivers

void* defaultAsioSysHandle() { return nullptr; }

std::vector<AsioDriverEntry> listSystemAsioDrivers() { return {}; }

AsioDriverInstance createSystemAsioDriver(const AsioDriverEntry& entry, std::string& error) {
    error = "ASIO drivers exist only on Windows (\"" + entry.name + "\" cannot be opened here).";
    return {};
}

#endif

AsioDriverProvider systemAsioDriverProvider() {
    AsioDriverProvider provider;
    provider.list   = [] { return listSystemAsioDrivers(); };
    provider.create = [](const AsioDriverEntry& entry, std::string& error) {
        return createSystemAsioDriver(entry, error);
    };
    return provider;
}

} // namespace hem::audio
