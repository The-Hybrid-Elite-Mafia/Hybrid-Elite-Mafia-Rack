cmake_minimum_required(VERSION 3.24)
project(HybridEliteMafia_RiffForgeStudio
        VERSION 0.1.0
        DESCRIPTION "Hybrid Elite Mafia -- RiffForge Studio (offline Windows x64 DAW)"
        LANGUAGES CXX)

# --- Global policy --------------------------------------------------------
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "" FORCE)
endif()

# --- Options --------------------------------------------------------------
option(HEM_BUILD_TESTS       "Build forge_verification test suite"             ON)
option(HEM_ENABLE_AVX2       "Enable AVX2 code paths when supported"           ON)
option(HEM_BUILD_UI          "Build the ImGui/GLFW/OpenGL UI (Windows only)"   OFF)
option(HEM_BUILD_VST3        "Build the VST3 host (Windows only)"              OFF)
option(HEM_BUILD_AUDIO_IO    "Build the miniaudio WASAPI/ASIO backend"         OFF)

# --- Compiler warnings ----------------------------------------------------
if(MSVC)
    add_compile_options(/W4 /permissive- /Zc:preprocessor /Zc:__cplusplus /utf-8)
    # Warnings-as-errors on real builds, but quiet about external headers.
    add_compile_options(/external:W0 /external:anglebrackets)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS NOMINMAX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Wshadow -Wconversion
                        -Wnon-virtual-dtor -Wold-style-cast -Wcast-align
                        -Wunused -Woverloaded-virtual -Wdouble-promotion
                        -Wformat=2)
endif()

# AVX2 flag -- Windows x64 (Intel i7-14700HX) + Linux sandbox both get it when
# the host CPU supports it, but the actual code path is gated at runtime via
# SimdDetect so a sandbox without AVX2 still runs.
if(HEM_ENABLE_AVX2)
    if(MSVC)
        add_compile_options(/arch:AVX2)
    else()
        include(CheckCXXCompilerFlag)
        check_cxx_compiler_flag(-mavx2 HEM_HAS_MAVX2)
        if(HEM_HAS_MAVX2)
            add_compile_options(-mavx2 -mfma)
        endif()
    endif()
endif()

# --- Core static library (pure DSP + DAW model, no I/O, no UI) ------------
add_library(hem_core STATIC
    src/core/AudioBuffer.cpp
    src/core/SimdDetect.cpp
    src/daw/Transport.cpp
    src/daw/Clip.cpp
)
target_include_directories(hem_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_features(hem_core PUBLIC cxx_std_23)

if(WIN32)
    target_compile_definitions(hem_core PUBLIC HEM_PLATFORM_WINDOWS=1)
else()
    target_compile_definitions(hem_core PUBLIC HEM_PLATFORM_WINDOWS=0)
endif()

# --- Tests ----------------------------------------------------------------
if(HEM_BUILD_TESTS)
    enable_testing()
    add_executable(forge_verification tests/forge_verification.cpp)
    target_link_libraries(forge_verification PRIVATE hem_core)
    add_test(NAME forge_verification COMMAND forge_verification)
    set_tests_properties(forge_verification PROPERTIES
        TIMEOUT 120
        FAIL_REGULAR_EXPRESSION "\\[FAIL\\]")
endif()

message(STATUS "HEM RiffForge Studio: core library configured "
        "(UI=${HEM_BUILD_UI} VST3=${HEM_BUILD_VST3} Audio=${HEM_BUILD_AUDIO_IO} "
        "Tests=${HEM_BUILD_TESTS} AVX2=${HEM_ENABLE_AVX2})")
