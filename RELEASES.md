# Previous releases

## Version 0.4.7

Tag: `0.4.7` · Downloads: 7754

# LEGO Marvel Super Heroes for Android 0.4.7

APK: `LegoMarvel-0.4.7.apk` (arm64-v8a, Android 9+, Vulkan 1.1).

Discord: http://discord.gg/df3cK2JCqs

<p align="center">
  <img width="768" height="432" alt="launcher-language-0 4 7" src="https://github.com/user-attachments/assets/f93d5d14-ce60-4ea3-83cc-caeccfd3c9cd" />
</p>

### Note

**Uninstall 0.4.6 before installing this version.** This version is signed with a new key, so Android will not install it over 0.4.6. Your saves are in the game folder and are kept.

##  Version 0.4.72
- Restored save fix.

## New
- **New launcher:**
  - It has the same layout as Oblivion and Skyrim, with Files, Graphics, and Input/Output tabs, in red.
  - The launcher is now translated into Spanish, Portuguese, Chinese, Japanese, Polish and Russian. It picks your phone's language on first start, and you can change it with the globe button.
  - Custom GPU drivers can be picked in the Files tab.

## Changed
- The port now runs on the same engine base as Oblivion for Android, including its DXVK version.
- Touch controls are always on. The eye button hides them, and the gear button opens the Touch & look settings.
- The FPS counter is now Off / Enabled / Full (Full adds CPU, GPU and RAM use to the display).
- The game's Video Settings menu is back to normal. The Nintendo A/B layout and touch options moved to the launcher.
- Changing graphics settings in game recompiles shaders about twice as fast: all 4 of the game's compile threads now work instead of 2, and the shader compiler runs faster.
- Smoother audio with no crackling under load.
- The launcher's options are saved in one file, `port/save/launcher_ini.txt`, instead of separate files in `port/save`.
- `port/log.txt` is now written from the moment the app opens. If the game closed unexpectedly, the next start records why and saves the crash report next to the log.

## Fixed
- Crash with "no recompiled code at 004e0b10".
- "From Screen-Res" stretched the picture on phones wider than 16:9. It now uses your screen's real shape, and 4:3, 16:9 and 16:10 show with black bars instead of being stretched.
- (Hopefully) audio stuttering/crackling.

Please attach `port/log.txt` from your LEGO Marvel folder to any bug report.


## 0.3.3

Tag: `0.3.3` · Downloads: 652

# LEGO Marvel Super Heroes for Android 0.3.3

Tag: `v0.3.3` · versionCode 33 · arm64-v8a · Android 9+ · Vulkan 1.1

<img width="480" height="270" alt="options" src="https://github.com/user-attachments/assets/7c890c85-748c-4f1f-b90c-1b4375217f38" />

## New
  - **FPS counter:** shows the frame rate in a corner of the screen.
  - **Gyro aiming:** while you hold X, tilting the phone moves the camera, as in the LEGO Batman port.

## Fixes
- **Crashes:** A handful of missed functions have been implemented.
- **Graphics:** Minor performance improvement via thread optimisation.

## Asset
| File | SHA-1 |
|---|---|
| `LegoMarvel-0.3.3.apk` | `06ca255d7da49f009a830e1c2cc95753ba4c7786` |

The APK is debug-signed. It contains no game data: use your own copy of the PC game, as described in the README.


## Version 0.3.4

Tag: `0.3.4` · Downloads: 23755

# LEGO Marvel Super Heroes for Android 0.3.4

Tag: `v0.3.4` · versionCode 34 · arm64-v8a · Android 9+ · Vulkan 1.1

## Fixes
- **Saves:** Saving and loading progress is now fully fixed. The port used to store “savedgames/slot1/game1” as one flat file named “savedgames_slot1_game1”, but tried to find a save slot by looking for the folder “savedgames/slot1/”. Saves now keep their real folders under port/save/steamcloud and saves made with older builds are moved into those folders on the first launch, so your existing saves should show up.

## Asset
| File | SHA-1 |
|---|---|
| `LegoMarvel-0.3.3.apk` | `06ca255d7da49f009a830e1c2cc95753ba4c7786` |

The APK is debug-signed. It contains no game data: use your own copy of the PC game, as described in the README.


## Version 0.4.6

Tag: `0.4.6` · Downloads: 20621

# LEGO Marvel Super Heroes for Android 0.4.6

APK: `LegoMarvel-0.4.6.apk` (arm64-v8a, Android 9+, Vulkan 1.1).
SHA-1: `1682a1990580f006d6114247664255e55cf409fb`

This is the first release since 0.3.3. Changes are listed against 0.3.3.

## New
- New control scheme copied over from the Skyrim port.
- Gyro aiming is set up in the controls config and only works while you hold X.

## Fixes
- Audio crackle and pops, worst in busy scenes, are fixed. There were two causes:
  - Android output: SDL's AAudio code gave up after 1 ms and threw away the rest of each chunk whenever the CPU was busy. It now writes every sample and has an 85 ms device buffer.
  - The game relies on a mastering limiter to tame loud mixes, and the port used to ignore it, so peaks were hard-clipped. The port now has its own limiter.
  - The audio mixer also runs at audio priority, with a queue that grows on its own if it falls behind.
- Crash "no recompiled code at 004e0b10", which hit after a long play session. A switch-table bug in the recompiler dropped the function, but it's fixed now.
- Startup "not a PE file" error. DLLs are now found whatever their filename case, and the message says which file is wrong and why.
- Mali GPUs: the clip-distance fix from the Skyrim port.

## Performance
- Threads and cores, with the Skyrim port's changes, including its later fixes for 4+4-core chips from 0.27.6.
  - The main game thread runs on the fast cores.
  - Thread priorities now actually apply.
  - Waits are cheaper: a brief spin before sleeping, and gentler back-off on busy waits.
- The Android performance hint (ADPF, Android 13+) covers the main thread and DXVK's render threads.
- Presents in immediate or mailbox mode where the phone offers it.
- D3D object lookups no longer take a global lock.
- Pipeline cache on disk, so later launches compile fewer shaders.

## Known issues
- Characters' faces show black, blocky patches up close. This is still unsolved without using custom shaders.

The APK is debug-signed. It contains no game data: use your own copy of the PC game, as described in the README. Please attach `port/log.txt` from your LEGO Marvel folder to any bug report.


## Version 0.3.1

Tag: `0.3.1` · Downloads: 1103

# LEGO Marvel Super Heroes for Android 0.3.1

Tag: `v0.3.1` · versionCode 31 · arm64-v8a · Android 9+ · Vulkan 1.1

This is the first release since 0.2.7. Changes are listed against 0.2.7.

## New
- **Launcher.** The app now opens on a start screen, like the LEGO Batman and Skyrim ports.
  - Pick the folder that holds your LEGO Marvel Super Heroes install (anywhere on internal storage or the SD card), then press Play.
  - The launcher checks the folder before you play: `LEGOMARVEL.exe`, the `GAME*.DAT` files, and `D3DX9_43.dll` / `D3DCompiler_43.dll` (in the folder itself or in `redist`). It also warns you if your `LEGOMARVEL.exe` isn't the Steam build the port was made from.
  - Files the port writes now live in `<game folder>/port`: saves and settings in `port/save`, plus `log.txt` and `last_exit.txt`. The first launch copies your saves across from the old `Android/data/com.tj.legomarvel/files/save`, and an install still in `Android/data/com.tj.legomarvel/files/game` is filled in for you.
- **Custom GPU drivers.** The launcher's GPU driver section installs driver zips in the format emulators use (Turnip, Mr. Purple's Adreno builds, or anything with a `meta.json`). Pick a driver or the system driver before pressing Play. The drivers are loaded with [libadrenotools](https://github.com/bylaws/libadrenotools).
- **Decode textures on the CPU.** A launcher test switch that decodes DXT textures on the CPU instead of the GPU. Loading is slower and memory use is higher, but it might fix Mali GPUs.

## Fixes
- **Crash:** "unimplemented instruction maskmovdqu at 0089abcf" no longer happens. The port was also missing 12 other MMX instructions, and those are now implemented too.
- **Graphics:** shaders now follow D3D9's maths rules (DXVK float emulation), so a zero-length vector gives 0 instead of an invalid value.

## Performance
- The recompiled game code is now built with full optimisation (`-O2`), tuned for the phone's CPU.
- Fixed a race in the indirect-call cache, where one thread could be handed another thread's function.
- The game's threads use every CPU core again. Fixing that race made multicore stable in testing. To pin them to one core (as in 0.2.7), create an empty `singlecore.txt` in `port/save`. The old `multicore.txt` switch is gone.

| File | Effect |
|---|---|
| `singlecore.txt` | Pins the game's threads to one core, as in 0.2.7. |
| `cpu_textures.txt` | Decodes textures on the CPU. This is the launcher's "Decode textures on the CPU" box. |
| `serial_shaders.txt` | Compiles shaders one at a time, with an on-screen status line. |
| `async_shaders.txt` | Draws while shaders compile, so objects pop in as they finish. |
| `dxvk_user.conf` | Not an empty file: any DXVK settings you put here are applied at launch. |

## Asset
| File | SHA-1 |
|---|---|
| `LegoMarvel-0.3.1.apk` | `7c876cfd5a0d55d4fda7b442fad8fd35eb9fff06` |

The APK is debug-signed. It contains no game data: use your own copy of the PC game, as described in the README.


## Version 0.2.7

Tag: `0.2.7` · Downloads: 604

# LEGO Marvel Super Heroes for Android 0.2.7

Tag: `v0.2.7` · versionCode 18 · arm64-v8a · Android 9+ · Vulkan 1.1

## Changes
- **Crash fix (test build):** the game could crash around 11,000 frames in, while a background thread was updating a shared list. The game was written for x86 CPUs, which keep every core's memory writes in order; phone CPUs don't. The game's own threads now share the phone's fastest core, so they see each other's writes in order, while shader compiles still spread across every core.
  - If the game runs noticeably slower, or you want the old behaviour, create an empty `multicore.txt` in `Android/data/com.tj.legomarvel/files/save/`.
- Shaders are handled as in 0.1.5: the game compiles them itself, fully in parallel, using the real GPU. There's no lock and no on-screen status line by default.
- No graphics settings are forced. On the first launch of 0.2.6 or later, a low `pcconfig.txt` from 0.1.8 to 0.2.5 is renamed `pcconfig_low.bak`, so the game starts from its own defaults.
- Kept from earlier versions: the Video and Port Settings menu (Resolution Scale, Touch Controls, Nintendo Button Layout, aspect ratio from the screen), the shader cache, the Marvel launcher icon, and the fix for a memory leak in the shader compiler.

## Known issues
- The first launch sits on a black screen for a while after the logos while shaders compile (about 0.6 s each on an Adreno 610). Later launches load them from the cache.

## Asset
| File | SHA-1 |
|---|---|
| `LegoMarvel-0.2.7.apk` | `aa6e273193de51c4eb7fc798c812dc1da0054257` |

The APK is debug-signed. It contains no game data: copy your own files to the phone as described in the README.


