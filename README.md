# BULLY 2 — PS2 Fan Project

An original, unofficial PlayStation 2 homebrew game prototype inspired by school-life open-world games. This project is not affiliated with Rockstar Games and does not use Rockstar game assets.

## Current target: Prototype 0.1

- PS2 homebrew ELF build using PS2DEV / PS2SDK / gsKit
- School courtyard placeholder scene
- DualShock 2 D-pad movement
- Player boundary clamping
- GitHub Actions build and artifact upload

The current scene is a 2D placeholder used to verify the PS2 toolchain, graphics initialization, and controller input. It is not yet the planned 3D game.

## Build

The GitHub Actions workflow builds the project inside the PS2DEV container:

- Workflow: **BULLY 2 PS2 Build**
- Trigger: push to `main` or manual dispatch
- Artifact: `BULLY2-PS2-build` containing `BULLY2.ELF` when compilation succeeds
- Container steps use POSIX `sh`, because the PS2DEV container does not include Bash.

For local builds in a configured PS2DEV environment:

```sh
make
```

## Controls

- D-pad: move the placeholder player

## Roadmap

1. Verify build and first boot
2. Replace placeholder with a 3D character
3. Add third-person camera
4. Build the first 3D school courtyard
5. Add simple NPC navigation
6. Expand into connected school and town areas

## Important

A successful CI build verifies compilation and ELF creation only. Actual rendering and controller behavior still need to be tested in a PS2 emulator or on PS2 hardware.
