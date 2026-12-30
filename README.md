# GTA Vice City · FluidU1

> **FluidU1 1.3.8 · Compatibility check**  
> The R5 manifest in this repository matches the 1.3.8 profile. Use the classic game data and a matching ARM64 engine. The R4 download below is a separate kit. We also verified the checksums of the launcher, engine and libraries in our local R5 set. A fresh launcher build produced a different checksum. Check your exact files against the target profile before installing. Earlier gameplay results were measured on previous builds. We have not run this package on a printer with 1.3.8 yet.

Vice City came closest to filling every refresh of the U1’s 45 Hz screen. Of the three games we tried, this was the smoothest on our test route.

**44.75 FPS** on the built-in 480 × 320 display · **362 MiB** peak sampled game memory · **ARM64** · **Mali-G52**

[FluidU1](https://github.com/jarczakpawel/fluid-u1) · [Previous R4 kit](https://github.com/AlphaStudioDE/GTA-Vice-City-Fluid-U1/releases/tag/v0.1.0-lab) · [USB manifest](fluid-game.json)

> **Earlier hardware tests · R5 developer kit**
> We launched GTA Vice City on a physical Snapmaker U1 with the shared portable adapter. The public kit contains the launcher, patches and packaging tools. You still need a compatible ARM64 engine, the original game data and a FluidU1 build with the adapter and the matching `gtavc` profile. Stock FluidU1 1.0.17 lacks this integration.

**[Previous R4 developer kit · v0.1.0-lab](https://github.com/AlphaStudioDE/GTA-Vice-City-Fluid-U1/releases/download/v0.1.0-lab/GTA-Vice-City-Fluid-U1-developer-kit-r4.zip)** · [Verify the download and check compatibility](LAUNCH-CHECK.md)

## R5 · Display and audio

This branch targets the FluidU1 Games R5 profile in FluidU1 1.3.8. The adapter corrects the vertical orientation on the built-in panel. The game opens at the main menu and waits for you to start.

Choose the speaker and volume in **FluidU1 Audio** before launching. Auto skips the DualSense audio interface and USB video adapters. An explicit selection takes priority. If the selected device is disconnected or the service is unavailable, the game starts silently. Relaunch the game to apply changes.

The previous R4 kit still has its original 3% limit. Keep the two versions separate. See [R5 checks](LAUNCH-CHECK.md).

## Bring your own game

Use the **classic Windows PC version** of GTA Vice City. We tested the Rockstar Games installation. The Definitive Edition uses different files. No Rockstar game files are included.

1. Find the installation directory containing **anim**, **audio**, **data**, **models** and **text**. The matching **gamefiles** directory from the engine checkout supplies additional interface files. Apply it only to the new copy.
2. Extract this kit and open a terminal in its directory. With Python 3.10 or later, check the game folder first. Replace the sample path with yours.

~~~sh
python prepare.py "D:/Program Files/Rockstar Games/Grand Theft Auto Vice City"
~~~

3. Once you have the trusted runtime described below, assemble a private copy in a new directory. The tool copies the data and writes the manifest last.

~~~sh
python prepare.py "D:/Program Files/Rockstar Games/Grand Theft Auto Vice City" --runtime runtime --overlay "miami/gamefiles" --output "output/GTA Vice City"
~~~

4. Copy the entire **GTA Vice City** directory from **output** to the root of your USB drive. Keep this layout.

~~~text
GTA Vice City/
  fluid-game.json
  bin/game
  engine/reVC
  lib/
  game/
    anim/
    audio/
    data/
    models/
    TEXT/
    gamecontrollerdb.txt
~~~

## Launch from FluidU1 Games

Once the compatible firmware and profile are installed, leave the printer idle, enable SSH recovery and connect a controller and the USB drive.

1. Open **FluidU1 Labs → Games → Add game**.
2. Select **GTA Vice City**, the folder containing `fluid-game.json`, then **Use this folder**.
3. Choose **Play from USB** to keep game data on the drive, or **Copy to printer** to install a local copy. Keep the drive connected until the copy completes or the USB session ends. Local installation requires space for the whole package plus 1 GiB free.
4. Select **GTA Vice City** in the library. Keep the printer idle until FluidU1 returns.

The adapter keeps saves in `/userdata/fluid-games/saves/pkg-gtavc`. Copying a package does not overwrite an existing local installation.

### If the game does not appear

- Check that the selected folder contains the manifest, `bin/`, `engine/`, `lib/` and `game/`. Selecting the inner `game/` folder will not work.
- The printer must have a trusted profile for this exact build. Keep `fluid-game.json` byte-for-byte identical, including line endings. A rebuilt engine or changed library needs updated checksums in the printer profile.
- The adapter verifies the launcher, engine and libraries before starting them from local staging. A profile copied onto the USB drive cannot authorize a build. Never run the game as root.

## Building the runtime

This recipe requires access to the FluidU1 frame transport. The firmware source and trusted supervisor are separate prerequisites.

- On Linux or WSL2, prepare a Debian ARM64 sysroot in **sysroot/** with Clang, LLD, CMake, Ninja, ARM64 GCC and the development libraries required by the engine. Use librw at e5e485b345b34557d5a4ae6020eaf848503edea4. The SDL2 shim implements the GLFW calls used by this port.
- Check out [Hezkore/re3](https://github.com/Hezkore/re3/tree/d561e624ad08295aea7acbb808c89bd337117650) at **d561e624ad08295aea7acbb808c89bd337117650** under **miami/** with its submodules. Apply **miami-u1.patch** from this kit to that checkout.
- Apply **sdl-u1.patch** to [SDL 2.32.10](https://github.com/libsdl-org/SDL/tree/release-2.32.10) and use unmodified [OpenAL Soft 1.23.1](https://github.com/kcat/openal-soft/tree/1.23.1). Cross-build both into the sysroot with ALSA, SDL offscreen and EGL/GLES support. Do not apply the historical R4 gain patch. The session mixer controls the output level.
- Run **bash build-engine.sh** from the kit directory. Compile **display.c** as **libU1present.so** with the FluidU1 EGL output, frame bridge, GPU producer and IPC sources. Stage this and the ARM64 shared libraries listed in **fluid-game.json** in **runtime/lib/**. The U1 supplies Mali and EGL.
- The supervisor must provide private saves, the game and runtime paths, audio selection and frame descriptors. It must check printer idle state, run unprivileged and restore FluidU1 on exit. Never run the game as root.

## R5 checks on the printer

On 28 December 2026 the menu was upright on the 480 × 320 screen. The game opened the DualSense input and the Jieli playback device with the system volume at 5%. The printer interface returned on exit. This was an internal-storage start test. USB installation and Bluetooth playback still need testing.

In a separate manual recording with a 30% test build, the LCD averaged **34.69 FPS** including startup and loading. The session stopped after about 62 seconds when the memory guard intervened. Long drives still need investigation.

## Earlier adapter test

On 26 December 2026, we launched this build from local storage through the shared adapter with audio muted. The physical LCD receiver counted **988 frames** during the startup test. FluidU1 returned after a timed stop. This test covered startup and recovery. The physical USB drive, on-screen install flow and controller exit still need an end-to-end test.

## What we measured during gameplay

The LCD receiver counted frames from roughly seconds 40–80 of a 95-second run with movement and stops. A virtual SDL controller drove the test. The printer rendered locally. No PC streaming or firmware flashing was involved. FluidU1 returned after the timed stop.

We verified menu navigation separately. USB audio playback was active, but listening quality and end-to-end USB launch still need confirmation. Performance varies with the scene.

## Credits

FluidU1 by **Damian Borkowski and Paweł Jarczak**. Thanks to the upstream engine, SDL and OpenAL contributors. Original game content belongs to its respective owners. Keep your assembled copy private.
