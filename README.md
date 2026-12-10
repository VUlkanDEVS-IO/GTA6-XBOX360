# GTA6-XBOX360

**Research and feasibility project for Xbox 360 RGH/JTAG.**

This repository investigates what can realistically be built for the Xbox 360 using public, clean-room homebrew tooling. The first deliverable is a small native XEX bring-up title, **not GTA VI** and not a conversion of the PS5/Xbox Series game.

## Important scope

GTA VI has no Xbox 360 release. Its original game assets, source code and engine are not included here. A complete port cannot be promised: the Xbox 360's Xenon CPU, Xenos GPU, memory limits and the original game's platform dependencies make feasibility highly uncertain.

The initial milestone validates the public xsdk toolchain, XEX2 packaging, display initialization, controller input and runtime logging on an RGH/JTAG console.

## Build

The GitHub Actions workflow builds the open-source [xsdk](https://github.com/xenosworks/xsdk) toolchain and SDK, compiles this project's C title, packages it as `GTA6_RESEARCH.xex`, and uploads a ZIP artifact.

The build uses only public source code and does not require Microsoft's proprietary XDK or leaked SDK files.

## Hardware test

1. Download the `GTA6-XBOX360-first-build` artifact from a successful Actions run.
2. Extract it to a folder on the Xbox 360 storage.
3. Launch `GTA6_RESEARCH.xex` from Aurora on an RGH/JTAG console configured to allow unsigned homebrew.
4. The title displays a colour test screen; move the sticks/triggers to change the colour and press Back to exit.
5. Check `GTA6_RESEARCH.log` beside the XEX for runtime diagnostics.

## Third-party components

- [xenosworks/xsdk](https://github.com/xenosworks/xsdk) — MIT-licensed open-source Xbox 360 homebrew SDK. Its own repository contains third-party notices for bundled components.

This repository is an independent research effort and is not affiliated with or endorsed by Rockstar Games or Microsoft. GTA and Xbox are trademarks of their respective owners.
