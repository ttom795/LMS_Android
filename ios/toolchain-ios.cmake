# Cross-compilation toolchain for iOS.
#
#   device:    -DCMAKE_TOOLCHAIN_FILE=ios/toolchain-ios.cmake
#   simulator: ... -DCMAKE_OSX_SYSROOT=iphonesimulator
#
# CMake has first-class iOS support since 3.14: CMAKE_SYSTEM_NAME=iOS makes it
# pick the iphoneos SDK, add -mios-version-min and produce Mach-O bundles.
set(CMAKE_SYSTEM_NAME iOS)

set(LB_IOS_DEPLOYMENT_TARGET "13.0" CACHE STRING "Minimum iOS version")
set(CMAKE_OSX_DEPLOYMENT_TARGET "${LB_IOS_DEPLOYMENT_TARGET}" CACHE STRING "" FORCE)

if(NOT CMAKE_OSX_SYSROOT)
    set(CMAKE_OSX_SYSROOT iphoneos CACHE STRING "" FORCE)
endif()
if(NOT CMAKE_OSX_ARCHITECTURES)
    set(CMAKE_OSX_ARCHITECTURES arm64 CACHE STRING "" FORCE)
endif()

# Probe compiles must not try to link an executable against the iOS crt.
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
