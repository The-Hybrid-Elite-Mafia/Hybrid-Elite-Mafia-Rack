# miniaudio

Vendored copy of [mackron/miniaudio](https://github.com/mackron/miniaudio)
v0.11.21, MIT-0 license. Single header, isolated to one translation unit
(src/audio/MiniaudioBackend.cpp) with the `MINIAUDIO_IMPLEMENTATION` define.
Do not include this header anywhere else -- it will multiply-define symbols.
