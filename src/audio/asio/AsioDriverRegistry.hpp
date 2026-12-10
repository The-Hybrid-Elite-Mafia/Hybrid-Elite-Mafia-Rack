#pragma once

// Where ASIO driver objects come from.
//
// On Windows the installed drivers are listed under
// HKEY_LOCAL_MACHINE\SOFTWARE\ASIO (64-bit registry view) and created
// through COM. On every other system the list is empty. The provider is a
// pair of functions so the verification gates can supply an in-process
// fake driver in place of the registry.

#include "audio/asio/AsioDevice.hpp"

#include <functional>
#include <string>
#include <vector>

namespace hem::audio {

struct AsioDriverEntry {
    std::string name;         // registry key name; this is the driver's id
    std::string clsid;        // "{xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx}"
    std::string description;  // friendly name, if the driver registered one
};

struct AsioDriverProvider {
    // Every installed driver. Never throws; empty when there are none.
    std::function<std::vector<AsioDriverEntry>()> list;
    // Creates the driver object. On failure returns an instance whose
    // `driver` is null and sets `error` to a plain-English reason. Must be
    // called on the thread that will make all further calls to the driver.
    std::function<AsioDriverInstance(const AsioDriverEntry&, std::string& error)> create;
};

// The real thing: registry + COM on Windows, an empty list elsewhere.
std::vector<AsioDriverEntry> listSystemAsioDrivers();
AsioDriverInstance createSystemAsioDriver(const AsioDriverEntry& entry, std::string& error);
AsioDriverProvider systemAsioDriverProvider();

// The window handle to give a driver's init() when the application has not
// supplied its own main window: the desktop window on Windows, null elsewhere.
void* defaultAsioSysHandle();

} // namespace hem::audio
