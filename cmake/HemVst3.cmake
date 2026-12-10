# VST3 hosting for RiffForge Studio.
#
# Fetches the official Steinberg VST3 SDK at a pinned release and compiles
# only the pieces a host needs into one static library (hem_vst3sdk). No
# VSTGUI, no SDK samples, no validator, and the SDK's own CMake project is
# never entered. The SDK is MIT licensed from 3.8.0 on (see LICENSE.txt in
# the fetched tree).
#
# Targets defined here:
#   hem_vst3sdk         Steinberg host-side + shared base sources (static)
#   hem_vst             our host code in src/vst (static, linked into hem_core)
#   hem_vst3_probe      tiny helper process used by the scanner in tests
# and, when HEM_BUILD_TESTS is ON (see hem_vst3_add_test_fixtures below):
#   hem_vst3sdk_plugin  Steinberg plugin-side sources for the test fixtures
#   HemTestGain / HemTestSynth / HemTestCrash   real .vst3 bundles

include(FetchContent)

set(HEM_VST3_SDK_TAG "v3.8.1_build_84" CACHE STRING
    "Pinned Steinberg VST3 SDK release tag (MIT licensed since 3.8.0)")

# Only the three submodules needed for hosting are cloned. SOURCE_SUBDIR
# points at a folder with no CMakeLists.txt so FetchContent downloads the
# tree without running the SDK's own build scripts.
FetchContent_Declare(hem_vst3sdk_src
    GIT_REPOSITORY https://github.com/steinbergmedia/vst3sdk.git
    GIT_TAG        ${HEM_VST3_SDK_TAG}
    GIT_SHALLOW    TRUE
    GIT_SUBMODULES "base" "pluginterfaces" "public.sdk"
    GIT_SUBMODULES_RECURSE FALSE
    SOURCE_SUBDIR  hem-no-sdk-cmake)
FetchContent_MakeAvailable(hem_vst3sdk_src)
set(HEM_VST3_SDK_DIR "${hem_vst3sdk_src_SOURCE_DIR}")

if(NOT EXISTS "${HEM_VST3_SDK_DIR}/public.sdk/source/vst/hosting/module.cpp")
    message(FATAL_ERROR
        "VST3 SDK sources are missing under ${HEM_VST3_SDK_DIR}. The build "
        "needs to download https://github.com/steinbergmedia/vst3sdk.git "
        "(tag ${HEM_VST3_SDK_TAG}) and its base / pluginterfaces / public.sdk "
        "submodules once at configure time.")
endif()

# Third-party code: silence its warnings on its own targets only.
function(hem_vst3_silence_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /w)
    else()
        target_compile_options(${target} PRIVATE -w)
    endif()
endfunction()

# Usage requirements shared by everything that includes SDK headers.
function(hem_vst3_sdk_usage target)
    target_include_directories(${target} SYSTEM PUBLIC "${HEM_VST3_SDK_DIR}")
    # The SDK refuses to compile unless exactly one of these is chosen.
    target_compile_definitions(${target} PUBLIC RELEASE=1)
    if(WIN32)
        target_compile_definitions(${target} PUBLIC UNICODE _UNICODE NOMINMAX)
    endif()
    target_compile_features(${target} PUBLIC cxx_std_23)
endfunction()

# --- Steinberg sources shared by host and plugins --------------------------
set(HEM_VST3_COMMON_SOURCES
    ${HEM_VST3_SDK_DIR}/base/source/baseiids.cpp
    ${HEM_VST3_SDK_DIR}/base/source/fbuffer.cpp
    ${HEM_VST3_SDK_DIR}/base/source/fdebug.cpp
    ${HEM_VST3_SDK_DIR}/base/source/fdynlib.cpp
    ${HEM_VST3_SDK_DIR}/base/source/fobject.cpp
    ${HEM_VST3_SDK_DIR}/base/source/fstreamer.cpp
    ${HEM_VST3_SDK_DIR}/base/source/fstring.cpp
    ${HEM_VST3_SDK_DIR}/base/source/timer.cpp
    ${HEM_VST3_SDK_DIR}/base/source/updatehandler.cpp
    ${HEM_VST3_SDK_DIR}/base/thread/source/fcondition.cpp
    ${HEM_VST3_SDK_DIR}/base/thread/source/flock.cpp
    ${HEM_VST3_SDK_DIR}/pluginterfaces/base/conststringtable.cpp
    ${HEM_VST3_SDK_DIR}/pluginterfaces/base/coreiids.cpp
    ${HEM_VST3_SDK_DIR}/pluginterfaces/base/funknown.cpp
    ${HEM_VST3_SDK_DIR}/pluginterfaces/base/ustring.cpp
    ${HEM_VST3_SDK_DIR}/public.sdk/source/common/commoniids.cpp
    ${HEM_VST3_SDK_DIR}/public.sdk/source/common/commonstringconvert.cpp
    ${HEM_VST3_SDK_DIR}/public.sdk/source/common/memorystream.cpp
    ${HEM_VST3_SDK_DIR}/public.sdk/source/vst/utility/stringconvert.cpp
    ${HEM_VST3_SDK_DIR}/public.sdk/source/vst/vstinitiids.cpp)

# --- Host-side SDK library -------------------------------------------------
set(HEM_VST3_HOST_SOURCES
    ${HEM_VST3_COMMON_SOURCES}
    ${HEM_VST3_SDK_DIR}/public.sdk/source/vst/hosting/hostclasses.cpp
    ${HEM_VST3_SDK_DIR}/public.sdk/source/vst/hosting/module.cpp
    ${HEM_VST3_SDK_DIR}/public.sdk/source/vst/hosting/pluginterfacesupport.cpp)
if(WIN32)
    list(APPEND HEM_VST3_HOST_SOURCES
        ${HEM_VST3_SDK_DIR}/public.sdk/source/vst/hosting/module_win32.cpp)
elseif(APPLE)
    message(FATAL_ERROR "RiffForge Studio's VST3 host targets Windows x64 and Linux only.")
else()
    list(APPEND HEM_VST3_HOST_SOURCES
        ${HEM_VST3_SDK_DIR}/public.sdk/source/vst/hosting/module_linux.cpp)
endif()

add_library(hem_vst3sdk STATIC ${HEM_VST3_HOST_SOURCES})
hem_vst3_sdk_usage(hem_vst3sdk)
hem_vst3_silence_warnings(hem_vst3sdk)
find_package(Threads REQUIRED)
target_link_libraries(hem_vst3sdk PUBLIC Threads::Threads ${CMAKE_DL_LIBS})
if(WIN32)
    target_link_libraries(hem_vst3sdk PUBLIC ole32 shell32 user32 gdi32)
endif()

# --- Our host (src/vst) ----------------------------------------------------
# Kept as its own library so the SDK's include path and its RELEASE macro
# never leak into the rest of the app's translation units.
add_library(hem_vst STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src/vst/Vst3Module.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/vst/Vst3Scanner.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/vst/Vst3Plugin.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/vst/Vst3EditorWindow.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/vst/InsertChain.cpp)
target_include_directories(hem_vst PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_features(hem_vst PUBLIC cxx_std_23)
target_link_libraries(hem_vst PRIVATE hem_vst3sdk)

# Helper process: loads one plugin file and writes what it found to a
# result file. The scanner runs plugins through it so a plugin that crashes
# while loading takes down the helper, not the studio. The main app answers
# the same command line itself (see src/main.cpp), so the shipped build
# needs no extra file; this small executable serves the test suite.
add_executable(hem_vst3_probe ${CMAKE_CURRENT_SOURCE_DIR}/src/vst/Vst3ProbeMain.cpp)
target_link_libraries(hem_vst3_probe PRIVATE hem_vst)

# --- Test fixtures: real plugins built from source -------------------------
function(hem_vst3_add_test_fixtures)
    add_library(hem_vst3sdk_plugin STATIC
        ${HEM_VST3_COMMON_SOURCES}
        ${HEM_VST3_SDK_DIR}/public.sdk/source/common/pluginview.cpp
        ${HEM_VST3_SDK_DIR}/public.sdk/source/main/moduleinit.cpp
        ${HEM_VST3_SDK_DIR}/public.sdk/source/main/pluginfactory.cpp
        ${HEM_VST3_SDK_DIR}/public.sdk/source/vst/vstaudioeffect.cpp
        ${HEM_VST3_SDK_DIR}/public.sdk/source/vst/vstbus.cpp
        ${HEM_VST3_SDK_DIR}/public.sdk/source/vst/vstcomponent.cpp
        ${HEM_VST3_SDK_DIR}/public.sdk/source/vst/vstcomponentbase.cpp
        ${HEM_VST3_SDK_DIR}/public.sdk/source/vst/vstparameters.cpp)
    hem_vst3_sdk_usage(hem_vst3sdk_plugin)
    hem_vst3_silence_warnings(hem_vst3sdk_plugin)
    set_target_properties(hem_vst3sdk_plugin PROPERTIES
        CXX_VISIBILITY_PRESET hidden VISIBILITY_INLINES_HIDDEN ON)

    if(WIN32)
        set(arch_dir "x86_64-win")
        set(entry_source ${HEM_VST3_SDK_DIR}/public.sdk/source/main/dllmain.cpp)
        set(binary_suffix ".vst3")
    else()
        set(arch_dir "${CMAKE_SYSTEM_PROCESSOR}-linux")
        set(entry_source ${HEM_VST3_SDK_DIR}/public.sdk/source/main/linuxmain.cpp)
        set(binary_suffix ".so")
    endif()
    set(fixture_root "${CMAKE_BINARY_DIR}/vst3_fixtures")
    set(HEM_VST3_FIXTURE_DIR "${fixture_root}" PARENT_SCOPE)

    # The trailing empty generator expression stops multi-config generators
    # from appending a per-configuration folder inside the bundle.
    function(hem_vst3_bundle_layout target)
        set(out "${fixture_root}/${target}.vst3/Contents/${arch_dir}/$<0:>")
        set_target_properties(${target} PROPERTIES
            PREFIX "" OUTPUT_NAME "${target}" SUFFIX "${binary_suffix}"
            LIBRARY_OUTPUT_DIRECTORY "${out}"
            RUNTIME_OUTPUT_DIRECTORY "${out}"
            CXX_VISIBILITY_PRESET hidden VISIBILITY_INLINES_HIDDEN ON)
    endfunction()

    # The SDK implements its control-part base class twice: once on its own
    # (two-piece plugins) and once folded into the one-piece plugin base.
    # The two cannot be linked into the same binary, so each fixture
    # compiles the one it uses.
    set(HemTestGain_sdk_source
        ${HEM_VST3_SDK_DIR}/public.sdk/source/vst/vsteditcontroller.cpp)
    set(HemTestSynth_sdk_source
        ${HEM_VST3_SDK_DIR}/public.sdk/source/vst/vstsinglecomponenteffect.cpp)

    foreach(fixture HemTestGain HemTestSynth)
        add_library(${fixture} MODULE
            ${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures/vst3/${fixture}.cpp
            ${${fixture}_sdk_source}
            ${entry_source})
        target_link_libraries(${fixture} PRIVATE hem_vst3sdk_plugin)
        target_include_directories(${fixture} PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures/vst3)
        # The SDK files compiled straight into the fixture are third-party
        # code: their warnings are silenced, the fixture's own file keeps
        # the full warning set.
        if(MSVC)
            set_source_files_properties(${entry_source} ${${fixture}_sdk_source}
                PROPERTIES COMPILE_OPTIONS "/w")
        else()
            set_source_files_properties(${entry_source} ${${fixture}_sdk_source}
                PROPERTIES COMPILE_OPTIONS "-w")
        endif()
        hem_vst3_bundle_layout(${fixture})
    endforeach()

    # A module that deliberately crashes when its factory is requested, to
    # prove the scanner survives a plugin that dies on load.
    add_library(HemTestCrash MODULE
        ${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures/vst3/HemTestCrash.cpp)
    hem_vst3_bundle_layout(HemTestCrash)

    # A module that never returns from its factory request, to prove the
    # scanner's probe timeout kills and reaps a hung plugin. It lives in its
    # own folder, away from the other fixtures, so the broad crash scan
    # never stalls on it -- only the dedicated hang gate scans it, with a
    # short timeout.
    set(hang_root "${CMAKE_BINARY_DIR}/vst3_fixtures_hang")
    set(HEM_VST3_HANG_DIR "${hang_root}" PARENT_SCOPE)
    add_library(HemTestHang MODULE
        ${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures/vst3/HemTestHang.cpp)
    set(hang_out "${hang_root}/HemTestHang.vst3/Contents/${arch_dir}/$<0:>")
    set_target_properties(HemTestHang PROPERTIES
        PREFIX "" OUTPUT_NAME "HemTestHang" SUFFIX "${binary_suffix}"
        LIBRARY_OUTPUT_DIRECTORY "${hang_out}"
        RUNTIME_OUTPUT_DIRECTORY "${hang_out}"
        CXX_VISIBILITY_PRESET hidden VISIBILITY_INLINES_HIDDEN ON)
endfunction()
