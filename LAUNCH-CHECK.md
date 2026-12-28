# GTA Vice City on FluidU1

This developer kit needs a separately built ARM64 engine and the classic PC game data. A different engine build requires a matching launcher profile from the maintainer. The Definitive Edition is incompatible.

## R5 verification

Use the R5 launcher, unmodified OpenAL Soft 1.23.1 and the matching firmware profile. The prepare tool verifies the runtime against [runtime-sha256.json](runtime-sha256.json) before copying. Different binaries require a separate profile review. Keep your own data and saves private.

With the printer idle, check that the main menu is upright and the controller moves the selection. Test mute and the selected speaker separately. After exiting, wait for the printer interface to return.

## Previous R4 download only

Download [GTA-Vice-City-Fluid-U1-developer-kit-r4.zip](https://github.com/AlphaStudioDE/GTA-Vice-City-Fluid-U1/releases/download/v0.1.0-lab/GTA-Vice-City-Fluid-U1-developer-kit-r4.zip) from the [release page](https://github.com/AlphaStudioDE/GTA-Vice-City-Fluid-U1/releases/tag/v0.1.0-lab). Run one of these commands from the download directory and compare the result with the SHA-256 below.

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath '.\GTA-Vice-City-Fluid-U1-developer-kit-r4.zip'
```

```sh
sha256sum 'GTA-Vice-City-Fluid-U1-developer-kit-r4.zip'
```

```text
2c2b53373d8c1724cd12588faa5326a0cf76d6281f44b5947891983610353ab7
```

## Before starting

Use a FluidU1 build with the matching Games adapter. The presence of the Games menu alone does not confirm compatibility. If the launcher does not recognize the folder, check the folder layout in the [setup guide](README.md) and confirm adapter support with the firmware maintainer. Keep the printer idle and leave the drive connected until FluidU1 returns.

The U1 integration tests used internal storage. Touchscreen registration from removable media, normal controller exit and save recovery still need a full test on the integrated firmware.
