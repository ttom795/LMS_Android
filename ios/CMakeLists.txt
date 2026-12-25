# iOS build for the LEGO Marvel Super Heroes static-recompilation port.
#
# Device:     cmake -S ios -B build-ios -G Ninja \
#               -DCMAKE_TOOLCHAIN_FILE=ios/toolchain-ios.cmake \
#               -DCMAKE_BUILD_TYPE=Release \
#               -DLB_MOLTENVK_ROOT=/path/to/moltenvk
# Simulator:  same plus -DCMAKE_OSX_SYSROOT=iphonesimulator
#
# Extra options:
#   -DLB_SMOKE=ON     build the D3D9-on-Metal smoke test instead of the game
#                     (needs no game files: proves dxvk+MoltenVK+SDL on iOS)
#   -DLB_STUB_GEN=ON  link a stub gen/ instead of recompiled game code, so the
#                     whole runtime+dxvk+SDL+MoltenVK link can be checked
#                     without any game files
#   -DLB_GEN_JOBS=n   parallel compiles of recompiled code (1-2 GB RAM each)
cmake_minimum_required(VERSION 3.21)
project(LegoMarvelIOS LANGUAGES C CXX OBJC)

set(LB_VERSION "0.5.0-ios.1" CACHE STRING "Bundle version")

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

# dxvk needs C++17 (optional, string_view, filesystem) and the recompiled code
# is GNU C11, same as the Android build.
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED OFF)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ------------------------------------------------------------------- layout
get_filename_component(LB_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)
set(LB_SDL2    "${LB_ROOT}/android/app/jni/SDL2")
set(LB_DXVK    "${LB_ROOT}/android/app/jni/dxvk")
set(LB_RUNTIME "${LB_ROOT}/runtime")
set(LB_GEN_DIR "${LB_ROOT}/gen" CACHE PATH "Recompiled game code (tools/regen_gen.sh)")

set(LB_MOLTENVK_ROOT "" CACHE PATH "MoltenVK package root (lib/libMoltenVK.a, include/vulkan)")
set(LB_SMOKE     OFF CACHE BOOL "Build the graphics smoke test instead of the game")
set(LB_STUB_GEN  OFF CACHE BOOL "Link ios/stubgen instead of gen/")
set(LB_GEN_JOBS  2   CACHE STRING "Parallel compiles of recompiled code")

# The recompiled code relies on x86 wrap-around and type-punning.
add_compile_options(-fno-strict-aliasing -fwrapv -Wno-everything)

# ------------------------------------------------------------------ MoltenVK
# Statically linked on purpose: iOS does not let an app dlopen a Vulkan loader,
# and SDL's uikit backend resolves vkGetInstanceProcAddr through dlsym(
# RTLD_DEFAULT), which a static libMoltenVK.a satisfies. dxvk itself calls
# vkGetInstanceProcAddr directly, so nothing needs a loader at runtime.
if(NOT LB_MOLTENVK_ROOT)
    message(FATAL_ERROR "Pass -DLB_MOLTENVK_ROOT=<dir with lib/libMoltenVK.a and include/vulkan>")
endif()
set(LB_MOLTENVK_LIB "${LB_MOLTENVK_ROOT}/lib/libMoltenVK.a")
if(NOT EXISTS "${LB_MOLTENVK_LIB}")
    message(FATAL_ERROR "MoltenVK not found at ${LB_MOLTENVK_LIB} (see ios/README.md for the layout)")
endif()

# dxvk's build expects a target called `vulkan`; on Apple that is MoltenVK.
add_library(vulkan INTERFACE)
target_include_directories(vulkan INTERFACE "${LB_MOLTENVK_ROOT}/include")
target_link_libraries(vulkan INTERFACE
    "${LB_MOLTENVK_LIB}"
    "-framework Metal" "-framework Foundation" "-framework CoreGraphics"
    "-framework QuartzCore" "-framework IOSurface" "-framework CoreVideo"
    "-framework UIKit")

set(LB_SDL_FRAMEWORKS
    "-framework UIKit" "-framework Foundation" "-framework CoreGraphics"
    "-framework QuartzCore" "-framework CoreAudio" "-framework AudioToolbox"
    "-framework AVFoundation" "-framework CoreMotion" "-framework CoreHaptics"
    "-framework GameController" "-framework OpenGLES" "-framework Metal"
    "-framework CoreVideo" "-framework CoreBluetooth")

# ---------------------------------------------------------------------- SDL2
# CMake 4 refuses cmake_minimum_required() below 3.5, which SDL still declares.
# This keeps the vendored copy untouched by raising the floor for subprojects.
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON  CACHE BOOL "" FORCE)
set(SDL_TEST   OFF CACHE BOOL "" FORCE)
set(SDL_VULKAN ON  CACHE BOOL "" FORCE)
add_subdirectory("${LB_SDL2}" "${CMAKE_BINARY_DIR}/sdl2" EXCLUDE_FROM_ALL)
# dxvk links plain `SDL2`; the static build names its target SDL2-static.
add_library(SDL2 ALIAS SDL2-static)

# The port's sources include <SDL2/SDL.h> (Android layout), while SDL keeps its
# headers in SDL2/include/SDL.h. Expose them as <SDL2/...> so nothing has to be
# edited. The SDL_config.h shipped in that directory dispatches on __IPHONEOS__,
# so the same shim works for the device and the simulator.
set(LB_SDL_INC "${CMAKE_BINARY_DIR}/iosinc")
file(MAKE_DIRECTORY "${LB_SDL_INC}")
execute_process(COMMAND ${CMAKE_COMMAND} -E create_symlink
                "${LB_SDL2}/include" "${LB_SDL_INC}/SDL2")

# ---------------------------------------------------------------------- dxvk
add_subdirectory("${LB_DXVK}" "${CMAKE_BINARY_DIR}/dxvk" EXCLUDE_FROM_ALL)

# ------------------------------------------------------- bundle metadata
set(MACOSX_BUNDLE_GUI_IDENTIFIER "com.tj.legomarvel")
set(MACOSX_BUNDLE_BUNDLE_NAME "LEGO Marvel")
set(MACOSX_BUNDLE_EXECUTABLE_NAME "legomarvel")
set(MACOSX_BUNDLE_SHORT_VERSION_STRING "${LB_VERSION}")
set(MACOSX_BUNDLE_BUNDLE_VERSION "${LB_VERSION}")
if(CMAKE_OSX_SYSROOT MATCHES "simulator")
    set(LB_SUPPORTED_PLATFORM "iPhoneSimulator")
else()
    set(LB_SUPPORTED_PLATFORM "iPhoneOS")
endif()

set(LB_BUNDLE_PROPS
    MACOSX_BUNDLE TRUE
    MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/Info.plist.in"
    MACOSX_BUNDLE_GUI_IDENTIFIER "${MACOSX_BUNDLE_GUI_IDENTIFIER}"
    MACOSX_BUNDLE_BUNDLE_NAME "${MACOSX_BUNDLE_BUNDLE_NAME}"
    MACOSX_BUNDLE_EXECUTABLE_NAME "${MACOSX_BUNDLE_EXECUTABLE_NAME}"
    MACOSX_BUNDLE_SHORT_VERSION_STRING "${MACOSX_BUNDLE_SHORT_VERSION_STRING}"
    MACOSX_BUNDLE_BUNDLE_VERSION "${MACOSX_BUNDLE_BUNDLE_VERSION}"
    XCODE_ATTRIBUTE_CODE_SIGNING_ALLOWED "NO"
    XCODE_ATTRIBUTE_CODE_SIGN_IDENTITY "")

# --------------------------------------------------------------------- smoke
# Creates a real IDirect3DDevice9 through dxvk on top of Metal. No game files.
if(LB_SMOKE)
    add_executable(legomarvel-smoke MACOSX_BUNDLE
        "${CMAKE_CURRENT_SOURCE_DIR}/smoke/smoke_main.cpp")
    target_compile_definitions(legomarvel-smoke PRIVATE LB_IOS=1 DXVK_NATIVE)
    target_include_directories(legomarvel-smoke PRIVATE "${LB_SDL_INC}")
    target_link_libraries(legomarvel-smoke PRIVATE dxvk_d3d9 SDL2main SDL2 ${LB_SDL_FRAMEWORKS} "-lm")
    set_target_properties(legomarvel-smoke PROPERTIES
        ${LB_BUNDLE_PROPS}
        MACOSX_BUNDLE_EXECUTABLE_NAME "legomarvel-smoke"
        MACOSX_BUNDLE_GUI_IDENTIFIER "com.tj.legomarvel.smoke"
        OUTPUT_NAME "legomarvel-smoke")
    return()
endif()

# ---------------------------------------------------------------------- game
if(LB_STUB_GEN)
    set(LB_GEN_SRC "${CMAKE_CURRENT_SOURCE_DIR}/stubgen/stub_gen.c")
    set(LB_GEN_INC "${CMAKE_CURRENT_SOURCE_DIR}/stubgen")
else()
    file(GLOB LB_GEN_SRC "${LB_GEN_DIR}/*.c")
    list(LENGTH LB_GEN_SRC LB_GEN_COUNT)
    if(LB_GEN_COUNT EQUAL 0)
        message(FATAL_ERROR "No recompiled code in ${LB_GEN_DIR}. Run tools/regen_gen.sh GAME first "
                            "(see README.md), or pass -DLB_STUB_GEN=ON for a link-only check.")
    endif()
    set(LB_GEN_INC "${LB_GEN_DIR}")
endif()

file(GLOB LB_RT_C   "${LB_RUNTIME}/*.c")
file(GLOB LB_RT_CXX "${LB_RUNTIME}/*.cpp")

add_library(lbgen OBJECT ${LB_GEN_SRC})
target_include_directories(lbgen PRIVATE "${LB_GEN_INC}" "${LB_RUNTIME}")
target_compile_definitions(lbgen PRIVATE GAME_MARVEL)
target_compile_options(lbgen PRIVATE -O1 -w)
# Each generated file needs 1-2 GB to compile; cap the parallel jobs.
set_property(GLOBAL APPEND PROPERTY JOB_POOLS gen=${LB_GEN_JOBS})
set_source_files_properties(${LB_GEN_SRC} PROPERTIES JOB_POOL gen)

add_executable(legomarvel MACOSX_BUNDLE
    ${LB_RT_C} ${LB_RT_CXX}
    "${LB_RUNTIME}/platform_ios.m"
    $<TARGET_OBJECTS:lbgen>)
target_compile_definitions(legomarvel PRIVATE GAME_MARVEL LB_IOS=1 DXVK_NATIVE)
target_include_directories(legomarvel PRIVATE "${LB_RUNTIME}" "${LB_GEN_INC}" "${LB_SDL_INC}")
target_compile_options(legomarvel PRIVATE -O2 -w)
target_link_libraries(legomarvel PRIVATE dxvk_d3d9 SDL2main SDL2 ${LB_SDL_FRAMEWORKS} "-lm")
set_target_properties(legomarvel PROPERTIES
    ${LB_BUNDLE_PROPS}
    OUTPUT_NAME "legomarvel")
