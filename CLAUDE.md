# Pokémon Universe — instructions for Claude Code

This folder is **pokeemerald-expansion-native** (uehlbran): a native 64-bit PC port of pokeemerald-expansion (pinned to expansion 1.17.2). We are using it as the base of a bigger project. Planning lives in a claude.ai Project ("Pokemon Universe"); this file carries the parts you need here.

## The project in one paragraph
One Pokémon game containing all 9 main regions (Kanto → Paldea) and every Pokémon, played as one continuous journey with in-game region transitions and **no reboot**. GBA look and feel, built on pokeemerald-expansion, running as a **native build** (not a GBA ROM) so there is **no 32MB size limit**. Target device: **Anbernic RG35XXSP** (Allwinner H700, 4× Cortex-A53, 1 GB RAM, 64-bit ARM Linux, 640×480 screen), installed later as a PortMaster port. Development happens on Windows + WSL (Ubuntu 24.04) in VS Code.

## Where we left off (read first)
The owner works on two computers, and Claude's local memory does not travel between them. **`docs/STATUS.md` is the shared record of progress, decisions and open questions.** Read it at the start of a session; update it (and commit it with the work) whenever work is committed or a decision is made. Keep only computer-specific notes in local memory.

## Where we are (details in docs/STATUS.md)
- **Done:** the port builds and runs on the PC (`tools/build-native.sh --os linux`, then
  `./build/native64/pokeemerald-native`) and on the handheld (`make -f Makefile.native
  handheld-package BITS=64 NATIVE_ARCH=aarch64`, docs/BUILDING.md). The game is far past 32 MB.
  Regions in: Hoenn (Emerald), Gen 1 Kanto (expansion's FRLG maps), Johto with Gen 2 Kanto
  (imported from smithk200's port). Every region follows `docs/REGION_TEMPLATE.md`.
- **Open:** see docs/STATUS.md ("Next") and the one list of known problems, docs/FIXES.md.
- **Later:** Gen 1 Kanto's second pass (`IS_FRLG` choices), then Sinnoh to test the template,
  then the other regions; story play-through tests (review phase 2).

## Documents
`docs/INDEX.md` says which documents are ours and which are expansion's or the native port's.
Ours: STATUS (where we are), FIXES (known problems), GAME_CHANGES, REGION_TEMPLATE,
UNIVERSE_DECISIONS (our decisions; DECISIONS.md is the port's), JOURNAL (the history).

## Testing
- Before a merge into main: `tools/test-merge.sh` (about 15 minutes; longer after a clean build): the PC's plain and sanitized
  builds and the handheld's AArch64 build under qemu (docs/UNIVERSE_DECISIONS.md, "The merge
  test set"). A merge needs every check to pass.
- While working: the replays a change touches (`tests/smoke/*.replay`) and `make -C platform
  test BITS=64` for platform code.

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
