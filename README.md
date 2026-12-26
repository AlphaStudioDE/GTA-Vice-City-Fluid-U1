# GTA Vice City · Fluid U1

Vice City came closest to filling every refresh of the U1’s 45 Hz screen. Of the three games we tried, this was the smoothest on our test route.

**44.75 FPS** on the built-in 480 × 320 display · **362 MiB** peak sampled game memory · **ARM64** · **Mali-G52**

[Fluid U1](https://github.com/jarczakpawel/fluid-u1) · [Download developer kit](https://github.com/AlphaStudioDE/GTA-Vice-City-Fluid-U1/releases/tag/v0.1.0-lab) · [USB manifest](fluid-game.json)

> **Developer preview.** This kit contains port changes, launcher source and packaging tools. You need a compatible ARM64 engine build and a Fluid Games portable adapter. Our U1 running Fluid 1.0.17 needed a separate test adapter. Copying this download to a flash drive alone will not launch the game.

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

5. On a build with portable USB support, connect a controller and the drive, enable recovery access and open **Fluid Labs → Games → Add game** while the printer is idle. Select the folder. If it is not detected, check adapter support before proceeding. Keep the drive connected. Never run the game during a print.

## Building the runtime

This recipe requires access to the Fluid frame transport. The firmware source and trusted supervisor are separate prerequisites.

- On Linux or WSL2, prepare a Debian ARM64 sysroot in **sysroot/** with Clang, LLD, CMake, Ninja, ARM64 GCC and the development libraries required by the engine. Use librw at e5e485b345b34557d5a4ae6020eaf848503edea4. The SDL2 shim implements the GLFW calls used by this port.
- Check out [Hezkore/re3](https://github.com/Hezkore/re3/tree/d561e624ad08295aea7acbb808c89bd337117650) at **d561e624ad08295aea7acbb808c89bd337117650** under **miami/** with its submodules. Apply **miami-u1.patch** from this kit to that checkout.
- Apply **sdl-u1.patch** to [SDL 2.32.10](https://github.com/libsdl-org/SDL/tree/release-2.32.10) and **volume03.patch** to [OpenAL Soft 1.23.1](https://github.com/kcat/openal-soft/tree/1.23.1). Cross-build both into the sysroot with ALSA, SDL offscreen and EGL/GLES support. The OpenAL test build limits sample amplitude to 3%.
- Run **bash build-engine.sh** from the kit directory. Compile **display.c** as **libU1present.so** with the Fluid EGL output, frame bridge, GPU producer and IPC sources. Stage this and the ARM64 shared libraries listed in **fluid-game.json** in **runtime/lib/**. The U1 supplies Mali and EGL.
- The supervisor must provide private saves, the game and runtime paths, audio selection and frame descriptors. It must check printer idle state, run unprivileged and restore Fluid on exit. Never run the game as root.

## What we measured

The LCD receiver counted frames from roughly seconds 40–80 of a 95-second run with movement and stops. A virtual SDL controller drove the test. The printer rendered locally. No PC streaming or firmware flashing was involved. Fluid returned after the timed stop.

We verified menu navigation separately. USB audio playback was active, but listening quality, a physical gamepad and end-to-end USB launch still need confirmation. Performance varies with the scene.

## Credits

Fluid U1 by **Damian Borkowski and Paweł Jarczak**. Thanks to the upstream engine, SDL and OpenAL contributors. Original game content belongs to its respective owners. Keep your assembled copy private.
