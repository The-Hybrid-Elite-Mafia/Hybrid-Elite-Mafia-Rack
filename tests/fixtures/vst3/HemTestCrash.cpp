// HemTestCrash.vst3 -- test fixture: a plugin file that dies while loading.
//
// It looks like a VST3 module (it exports the entry points a host calls),
// but asking for its plugin list performs an illegal memory write, exactly
// like a badly broken commercial plugin would. The scanner gate uses it to
// prove that such a plugin is reported as failed and the scan carries on.

#if defined(_WIN32)
#  define HEM_FIXTURE_EXPORT extern "C" __declspec(dllexport)
#else
#  define HEM_FIXTURE_EXPORT extern "C" __attribute__((visibility("default")))
#endif

namespace {

[[noreturn]] void crashNow() {
    for (;;) {
        // Writing through a null pointer the compiler cannot see through.
        volatile int* volatile nowhere = nullptr;
        *nowhere = 0x48454D;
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

HEM_FIXTURE_EXPORT void* GetPluginFactory() { crashNow(); }
