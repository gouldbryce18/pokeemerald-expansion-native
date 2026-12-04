# Project status: where we left off

This file is the shared "memory" between computers. Claude Code reads it at the start of a session and updates it whenever work is committed. **Pull before you start, push before you switch computers.**

Last updated: 2026-12-03, on branch `feature/add-johto`.

## Right now: Johto, step J1 (branch `feature/add-johto`, does not build yet)

J1 is the first small slice of Johto: New Bark Town → Elm's lab → Route 29 → Cherrygrove, reached through the debug warp. The work so far is saved in commit cc2b65b ("Mid-add of johto stopped due to usage limits").

Done:
- `tools/universe/import_gs.py` with `gs_maps.json`: imports 14 maps plus their layouts, tilesets (`*_gs.h`, animations off), map sections, heal locations, wild Pokémon, `metatile_labels_gs.h`, and `gs_patches/` (`--save-patches`).
- `tools/universe/gen_johto_ids.py` → `flags_johto.h` / `vars_johto.h`, stored in Johto's part of the save (`gJohtoSave`; see `event_data.c`, `inspect_args.c`).
- `src/johto.c`: NameRival, SetTimeBasedEncounters (does nothing for now), the Johto rival name; MULTI_DAYS_OF_WEEK; ITEM_MYSTERY_EGG; `data/scripts/gs_common.inc`; stand-in songs in `songs_gs.h`.

Left for J1, in order:
1. 7 object sprites: BATTLE_GIRL, FR_LASS, NURSE_CHANSEY, PROF_ELM, SCIENTIST_F, SCIENTIST_M, SILVER. smithk200 uses its own palette tags, so each needs adapting.
2. 3 rival trainer battles and Silver's battle picture. Johto/Kanto trainer ids clash with Emerald's (the same problem as Kanto step M4), so a stopgap may be needed.
3. Build-fix loop: `tools/build-native.sh --os linux` until it builds. Started: the duplicate `ITEM_MYSTERY_EGG` is removed and its icon declared in `include/graphics.h`. The next error is `src/johto.c`: `EOS` undeclared.
4. A replay test through New Bark Town.
5. Docs (`docs/GAME_CHANGES.md`; credit HnS and smithk200 in `docs/DECISIONS.md`), then commit.

Known later problems:
- Music is deferred: about 760 samples. smithk200's HQ-Mixer is GPLv3 and must not be taken.
- Map sections: only 44 are free before 0xFD, and Johto needs about 54 (a J2 problem).

## Johto decisions

- Source: **smithk200/Gold-And-Silver-Gen-3-Decomp** (Heart & Soul ported onto expansion 1.16.3) to copy from; **Pokémon Heart & Soul (HnS)** as the reference for what is correct. The owner has permission to use both; credit both in `docs/DECISIONS.md` and in commits.
- Local copies of the sources: `~/personal/johto-source/` (on the first computer; clone again on another).
- Import Johto the same way Kanto was imported. Johto gets its own flag/var block (smithk200 reuses Emerald's flag numbers, which would clash).
- HnS's HGSS-era Kanto is imported as well, as a separate Kanto: the Gen 2 story is replayed in full, including its Kanto. The FRLG Kanto stays as the Gen 1 Kanto.
- Size of the job: 413 Gen 2 maps (Johto + HGSS Kanto), 77 new tilesets, 51 HG songs, about 320 object sprites, 575 flags, 63 vars, 287 trainers, about 15 new specials, plus bug_contest.inc, pokegear.c and sliding_puzzle.c. smithk200 changed about 170 of expansion's src files.
- Plan: J1 slice first, then the rest in batches.

Still for the owner to decide:
- Where Johto goes in the journey (Mom's truck currently links Kanto to Hoenn).
- The player character in Johto (Red or Ethan).

## Finished and merged to main

- **Start room** (PR #2): a room before the moving truck, one-way into the truck.
- **Kanto K0** (in main): FireRed builds natively with `tools/build-native.sh --os linux --game firered`; six port problems fixed.
- **Kanto in Emerald** (PR #4): New Game starts in Kanto as JOEY (rival BLUE) in Red's bedroom, skipping Oak. Mom offers the move to Hoenn (moving truck). Settings: NEW_GAME_IN_KANTO, NEW_GAME_SKIP_FRLG_GUIDE, NEW_GAME_SKIP_OAK, KANTO_MOM_MOVES_TO_HOENN. Pallet Town is also reachable from the debug menu (Utilities > Warp, group 37, map 0). Quickstart (SELECT on the title screen) still starts in Hoenn.
- **Region save** (PR #5): a 1 MiB save, 256 sectors. Each slot is 64 sectors: SaveBlock2 1, SaveBlock1 8, PC 32, regions 20 (2 per region), spare 3. Special sectors at 128–131. `gSaveRegions`, `gKantoSave` in `include/region_save.h`. Save layout id 2; old saves are refused (fine with the owner).

## Not done yet, outside Johto

- Kanto M3: badges and VAR_STARTER_MON are shared between regions (badge rule undecided).
- Kanto M4: IS_FRLG choices by region (player sprite, trainers, wild Pokémon, music, region map).
- Kanto M5: a real way into Kanto/out of it (Mom's truck is a test; the owner wants it only at Kanto's end eventually).
- Start room: no way back in; not yet redrawn in Porymap.
- Phase 0B size checks: only S1 is done; S2–S6 are not.

## How the owner likes to work

- Tests only at merge time: after each change, build it, commit it (noting it is untested) and let the owner try it. Before a PR/merge, run the full set: the Hoenn opening, debug-menu and Kanto replays on the plain and sanitized builds, plus `make check` (about 5 minutes). Re-record replays that are out of date.
- Other reusable references (owner has permission): **Super Emerald** (same expansion version) as the technical model for combining regions; **Crossroads** as the model for keeping full stories.
