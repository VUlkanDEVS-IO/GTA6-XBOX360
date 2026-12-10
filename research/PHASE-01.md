# Phase 01 — Native XEX bring-up

## Objective

Prove that the public PowerPC Xenon toolchain and xsdk can produce a native XEX2 title for an Xbox 360 RGH/JTAG console.

## Included in the first executable

- SDK startup and runtime logging.
- Xenos GPU/display initialization at the SDK's 720p display mode.
- Controller polling through the public xsdk input interface.
- A flat colour test frame controlled by the analog sticks and triggers.
- Clean exit through the controller Back button.

## Acceptance criteria

- [ ] GitHub Actions completes the cross-toolchain build.
- [ ] xsdk runtime library builds.
- [ ] CMake compiles and links the title.
- [ ] xsdk ELF-to-XEX2 packer emits a non-empty XEX.
- [ ] Artifact is downloaded and copied to an RGH/JTAG console.
- [ ] Aurora launches the title.
- [ ] Display and controller are verified on physical hardware.

A successful CI build proves compilation and packaging only. It does not prove that the title runs on physical hardware; that requires a console test and its log.

## Explicit non-goals

This milestone does not implement GTA VI, emulate PS5/Xbox Series hardware, load Rockstar game assets, or claim gameplay compatibility.
