# LEGO Marvel Super Heroes for iOS

An iOS port of this static-recompilation project, built on the same code that
runs on Android: the recompiled game is plain C compiled for `arm64`, dxvk
translates D3D9 to Vulkan, and [MoltenVK](https://github.com/KhronosGroup/MoltenVK)
translates Vulkan to Metal.

```
LEGOMARVEL.exe (D3D9) → dxvk → Vulkan → MoltenVK → Metal
```

Nothing about the game is emulated at runtime, so there is no JIT: the App Store
rule that keeps emulators off iOS does not apply technically. Distribution is
still sideload-only, because the app ships no game data (see below).

## What works, what is unproven

| Piece | State |
|---|---|
| Recompiled code (`gen/`) | Unchanged, CPU-independent, compiles for `arm64-ios` |
| dxvk D3D9 | One platform file differs from Linux (`util_env_darwin.cpp`); everything else is untouched |
| Vulkan loading | Static `libMoltenVK.a`. dxvk resolves `vkGetInstanceProcAddr` at link time and SDL's uikit backend uses `dlsym(RTLD_DEFAULT)`, so no loader and no `dlopen` |
| SDL2 window, input, audio, controllers | SDL2 2.30.9 already in the tree, its iOS backend was already there |
| Touch overlay | Same overlay as Android, enabled by `LB_IOS` |
| Game files location | `Documents/game`, visible in the Files app (`UIFileSharingEnabled`) |
| Crash handler with register dump | Android only, not ported yet |
| Memory pressure | Unproven on device. The game wants ~3 GB resident; expect 8 GB iPhones/iPads only |
| Performance | Unproven on device |

The graphics path can be checked without any game files, which is the fastest
way to find out whether this port is viable at all — see "Smoke test" below.

## Requirements

* macOS with Xcode 15 or newer (the iOS SDK and `xcrun` are needed)
* CMake 3.21+, Ninja
* Your own PC copy of LEGO Marvel Super Heroes (2013) to generate `gen/`

## 1. Generate the recompiled code (once, hours)

Same as the Android instructions in the top-level README: put `LEGOMARVEL.exe`,
`D3DX9_43.dll` and `D3DCompiler_43.dll` in a folder and run

```sh
tools/regen_gen.sh GAME
```

This writes ~410 MB of C into `gen/`. It is git-ignored and must never be
committed or redistributed: it is derived from the game.

## 2. Smoke test: does D3D9-over-Metal work here?

Needs no game files. It creates a real `IDirect3DDevice9` through dxvk on top of
MoltenVK, clears and presents three frames, and prints `SMOKE: PASS`.

```sh
./ios/scripts/fetch-moltenvk.sh ios-arm64_x86_64-simulator /tmp/mvk-sim
cmake -S ios -B build-smoke-sim -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/ios/toolchain-ios.cmake" \
  -DCMAKE_OSX_SYSROOT=iphonesimulator \
  -DLB_SMOKE=ON -DLB_MOLTENVK_ROOT=/tmp/mvk-sim
cmake --build build-smoke-sim --target legomarvel-smoke -j 4
./ios/scripts/run_simulator_smoke.sh build-smoke-sim/legomarvel-smoke.app com.tj.legomarvel.smoke
```

For a device build, drop `-DCMAKE_OSX_SYSROOT` and use the `ios-arm64` slice.

## 3. Build the app

```sh
./ios/scripts/fetch-moltenvk.sh ios-arm64 /tmp/mvk
cmake -S ios -B build-ios -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/ios/toolchain-ios.cmake" \
  -DCMAKE_BUILD_TYPE=Release \
  -DLB_MOLTENVK_ROOT=/tmp/mvk
cmake --build build-ios --target legomarvel -j 4
```

Each recompiled file needs 1-2 GB of RAM to compile, so `-j` is capped for those
through `-DLB_GEN_JOBS=2` (default). Raise it only if the machine has the RAM.

A link-only check that skips the game files entirely:

```sh
cmake -S ios -B build-link -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/ios/toolchain-ios.cmake" \
  -DLB_STUB_GEN=ON -DLB_MOLTENVK_ROOT=/tmp/mvk
cmake --build build-link --target legomarvel -j 4
```

## 4. Package and install

```sh
./ios/scripts/make_ipa.sh build-ios/legomarvel.app LEGOMarvel-iOS-unsigned.ipa
```

The IPA is unsigned. Install it with AltStore, Sideloadly or Xcode, which
re-sign it with your Apple ID (free accounts must re-sign every 7 days) or a
paid developer certificate (1 year).

Then copy the game into the app's Documents folder:

* from a Mac/PC: Finder or iTunes File Sharing → the app → copy the contents of
  your PC install into `game/`
* on the device: the Files app, if the folder was shared through iCloud Drive

`Documents/log.txt` is rewritten on every launch; that is the file to attach to
a bug report.

## 5. Continuous integration

`.github/workflows/ios.yml` has three jobs:

| Job | Needs | What it proves |
|---|---|---|
| `graphics-smoke` | nothing | dxvk compiles and links for `arm64-ios`, and (in the simulator) that D3D9 device creation works on Metal |
| `link-check` | nothing | the whole port — runtime, dxvk, SDL, MoltenVK — compiles and links against a stub `gen/` |
| `ipa` | a URL with `gen.tar.gz` | the real app builds and an unsigned IPA is produced |

To run the full build, upload `gen/` somewhere the runner can reach and pass the
URL:

```sh
tar czf gen.tar.gz -C . gen
# upload as a release asset or artifact, then:
gh workflow run iOS -f gen_url=https://.../gen.tar.gz -f gen_jobs=2
```

The tarball is expected to contain a single top-level `gen/` directory. Keep it
private: it is game-derived code.

The runner image is an input (`runner`, default `macos-15`): GitHub retires
macOS images regularly, and a retired label fails the whole run with
"configuration 'macos-XX-arm64-us-default' is not supported" before any step
starts. Check the available labels in the GitHub-hosted runners reference.

Note that a macOS runner has 3 cores, 7 GB of RAM and a 6 hour job limit. The
first full build is the expensive one; expect a few hours.

## Known gaps

* Crash handler: `runtime/main.c` has an Android-only register dump. iOS gets
  the no-op branch.
* Saves on suspend: the port flushes stdio when iOS sends
  `SDL_APP_WILLENTERBACKGROUND`, but the game is not asked to write its save.
* App icon: the Android build extracts it from `LEGOMARVEL.exe`
  (`tools/make_icon.py`); the iOS bundle has no icon set yet.
* Not tested on a device. Everything above the graphics stack is written from
  the Android code and the SDL/dxvk sources, not from a run on hardware.

## Legal

Same as the rest of the project: no game code or data is included here, and
nothing produced from the game may be redistributed. LEGO and Marvel own their
respective properties; this is an unofficial fan port with no affiliation.
