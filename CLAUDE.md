# Pokémon Universe — instructions for Claude Code

This folder is **pokeemerald-expansion-native** (uehlbran): a native 64-bit PC port of pokeemerald-expansion (pinned to expansion 1.17.1). We are using it as the base of a bigger project. Planning lives in a claude.ai Project ("Pokemon Universe"); this file carries the parts you need here.

## The project in one paragraph
One Pokémon game containing all 9 main regions (Kanto → Paldea) and every Pokémon, played as one continuous journey with in-game region transitions and **no reboot**. GBA look and feel, built on pokeemerald-expansion, running as a **native build** (not a GBA ROM) so there is **no 32MB size limit**. Target device: **Anbernic RG35XXSP** (Allwinner H700, 4× Cortex-A53, 1 GB RAM, 64-bit ARM Linux, 640×480 screen), installed later as a PortMaster port. Development happens on Windows + WSL (Ubuntu 24.04) in VS Code.

## Where we left off (read first)
The owner works on two computers, and Claude's local memory does not travel between them. **`docs/STATUS.md` is the shared record of progress, decisions and open questions.** Read it at the start of a session; update it (and commit it with the work) whenever work is committed or a decision is made. Keep only computer-specific notes in local memory.

## Where we are (original plan; see docs/STATUS.md for current state)
- **Phase 0A (done):** port builds with `tools/build-native.sh --os linux` and runs (`./build/native64/pokeemerald-native`).
- **Phase 0B (now): "Can it go past 32MB?"** — a go/no-go size test. Work on branch `size-test`.
- Later phases: make it run like the final product (controller, 640×480, ARM64 CI) → prove Emerald can be edited → a one-room test region that transitions into Emerald's Littleroot and back (region files, per-region save sections) → handheld → grow the test room into Kanto.

## Phase 0B checks
Run each on x86-64 first, then on an AArch64 build under `qemu-aarch64`. Suggested order: S4, S1, S2, S5, S6, S3.

| # | Check | Pass when |
|---|-------|-----------|
| S1 | Add 64MB+ of dummy data built into the program | Builds, starts, reaches the title screen |
| S2 | Put a copy of a real Emerald map (renamed, sign reads "past 32MB") **after** the padding; warp into it | Map loads, draws, sign reads correctly, can walk out |
| S3 | Load 64MB+ from a separate file at runtime into low memory; read a map/text from the far end | Same as S2, for file-loaded data |
| S4 | Find anything assuming game data fits the GBA 32MB cartridge window (checks against 0x08000000–0x09FFFFFF / 0x0A000000, linker or memory-map limits, build-tool size limits) | Nothing found, or each finding listed with a fix |
| S5 | Memory use and frame time with padding in | Memory well under 512 MB; frame time unchanged |
| S6 | Expansion's test suite on the padded build | Same results as unpadded |

Report results as a short table (check, result, evidence). Keep padding/test code behind a build option so it can be switched off.

## Handheld-safe rules (always)
- H1: Always build 64-bit. Never `-m32`.
- H2: Compile with `-funsigned-char` (ARM `char` is unsigned).
- H3: No x86-only code (intrinsics, inline asm) outside the platform layer.
- H4: SDL2 only for window/audio/input/timing; draw in software into one SDL texture; no desktop OpenGL.
- H5: Fixed 240×160 internal picture; scale only at the end (target 640×480, 2× with border).
- H6: Gamepad first (SDL GameController API); only GBA buttons required.
- H7: No fixed paths: data relative to the executable; saves/settings in one configurable folder.
- H8: Memory well under 512 MB; watch frame time.
- H9: Everything must also cross-compile for AArch64 and pass tests under `qemu-aarch64`.
- H10: The GBA ROM build is not kept (owner decision, 2026-12-03): only the native build matters. Game changes need not keep the GBA ROM building or identical.
- H11: Use AddressSanitizer/UBSan in debug builds.
- H12: Keep all memory the game addresses below 4 GB (the port's 64-bit build relies on low-memory placement), including any loaded region files.

## How to work in this repo
- Two kinds of change to expansion's files:
  - Port fixes (hardware, pointer width, platform): as the port does them, under `PLATFORM_NATIVE` guards, each logged in `docs/UPSTREAM_MODIFICATIONS.md`.
  - Game changes (maps, scripts, story, gameplay, settings): no guard and no `#line` needed; log each in `docs/GAME_CHANGES.md` (file, what, why), so an expansion upgrade knows what is ours.
- Read `docs/` (FAQ, RUNNING, UPGRADING) before large changes.
- Explain your plan before editing; keep changes small and on a branch; commit with clear messages.
- Don't delete or rewrite large parts of upstream code without asking.
- Ask before installing system packages with `sudo`.
- The owner is new to C and decomp work: explain findings in plain language, and say what to run and what to look for.
