// HemTestHang.vst3 -- test fixture: a plugin file that never finishes
// loading. It exports the entry points a host calls, but asking for its
// plugin list blocks forever, exactly like a commercial plugin that
// deadlocks or waits on a dongle/network at scan time. The scanner gate
// uses it to prove the out-of-process probe is killed on timeout, the
// child is reaped (no zombie), and the scan carries on to the next plugin.

#if defined(_WIN32)
#  define HEM_FIXTURE_EXPORT extern "C" __declspec(dllexport)
#  include <windows.h>
#else
#  define HEM_FIXTURE_EXPORT extern "C" __attribute__((visibility("default")))
#  include <ctime>
#endif

namespace {

[[noreturn]] void hangForever() {
    for (;;) {
#if defined(_WIN32)
        Sleep(60000);
#else
        timespec ts{1, 0};
        nanosleep(&ts, nullptr);
#endif
    }
}

} // namespace

#if defined(_WIN32)
HEM_FIXTURE_EXPORT bool InitDll() { return true; }
HEM_FIXTURE_EXPORT bool ExitDll() { return true; }
#else
HEM_FIXTURE_EXPORT bool ModuleEntry(void*) { return true; }
HEM_FIXTURE_EXPORT bool ModuleExit() { return true; }
#endif

HEM_FIXTURE_EXPORT void* GetPluginFactory() { hangForever(); }
