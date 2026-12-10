# miniaudio

Vendored copy of [mackron/miniaudio](https://github.com/mackron/miniaudio)
v0.11.21, MIT-0 license. Single header, isolated to one translation unit
(src/audio/MiniaudioBackend.cpp) with the `MINIAUDIO_IMPLEMENTATION` define.
Do not include this header anywhere else -- it will multiply-define symbols.

## Local patch

One change from upstream v0.11.21, marked `HEM patch` in `miniaudio.h`
(`ma_init_pa_mainloop_and_pa_context__pulse`): when PulseAudio is installed
but no sound server can be reached, upstream freed the main loop but not the
`pa_context` it had just created (a memory leak on every failed context
init, found by AddressSanitizer in `forge_verification`). The two failure
branches now release the context with `pa_context_unref` first. Linux only;
the Windows build does not compile this code.
