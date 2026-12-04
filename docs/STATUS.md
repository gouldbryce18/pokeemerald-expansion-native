# Project status: where we left off

This file is the shared "memory" between computers. Claude Code reads it at the start of a session and updates it whenever work is committed. **Pull before you start, push before you switch computers.**

Last updated: 2026-12-03, on branch `feature/add-johto` (J1 done and tested; PR to main next).

## Right now: Johto, step J1 done and tested (branch `feature/add-johto`, PR to main)

J1, the first slice of Johto, **builds and plays**: New Bark Town → Elm's lab → Route 29 → Cherrygrove City, reached with the debug menu (Utilities > Warp, group 77, map 4, warp 0: the player's bedroom). `tests/smoke/johto_j1.replay` plays it from the bedroom to the end of Silver's first battle (it passes; it is not part of run.sh).

What it took (details in `docs/GAME_CHANGES.md` and `docs/DECISIONS.md`, "Johto from Heart & Soul"):
- The importer (`tools/universe/import_gs.py`) brings 14 maps and 9 tilesets. The port's tilesets have three layers per metatile; the importer converts them to our two (only 7 of 47,969 metatiles in the whole port use three). Johto's layouts use FRLG's 640/384 tileset split, now possible for an Emerald-format layout (`layout_version` "gs", `MapLayout.frlgTilesetSplit`).
- Johto's flags and vars in `gJohtoSave`; a start-of-game flag script for Johto (`EventScript_ResetAllMapFlagsJohto`).
- 7 sprites, Silver's battle picture, 3 rival trainers in Emerald's spare trainer slots 855-857 (stopgap), 38 berry tree ids (90-127).
- The debug menu's Set Flag / Set Var now reach Kanto's and Johto's flags and vars.

**The journey's order, Kanto → Johto → Hoenn (2026-12-03, `MOM_MOVES_TO_NEXT_REGION`):** in a game begun in Kanto, Mom in Red's house offers the move to Johto (YES: in bed in New Bark Town, where Heart & Soul starts). In New Bark Town, Mom offers the move to Hoenn (YES: Emerald's moving truck). For now both happen at any point of the story. Both replays are re-recorded: `kanto_to_johto.replay` (YES/NO) and `kanto_to_hoenn.replay`, which now plays the whole journey Kanto → Johto → Hoenn.

**Merge test set, 2026-12-03 (64-bit):** all pass on the plain and sanitized builds, with no sanitizer reports: `run.sh`, `run_debug_menu.sh`, `kanto_opening`, `kanto_to_johto`, `kanto_to_hoenn`, `johto_j1`. `make check`: 5437 passed, 9 assumption failures, of 5893 (the same as before Johto).

Next:
- Merge J1 into main (PR).
- Then J2: more of Johto in batches (Route 30, Mr. Pokémon, Violet City, ...). J2's trainers first need each region's own trainer table (see Known gaps).

Known gaps:
- Shared names (badges, `VAR_STARTER_MON`, `FLAG_SYS_POKEMON_GET`) are Hoenn's, as with Kanto (M3).
- Trainers: Johto has 287; Emerald has only 6 spare slots left. Each region needs its own trainer table (Kanto M4) before J2's trainers.
- Music is stand-ins: about 760 samples; smithk200's HQ-Mixer is GPLv3 and must not be taken.
- Tileset animations are off (water, flowers do not move).
- Map sections: only 44 free before 0xFD, and Johto needs about 54 (a J2 problem).
- Warps to maps not imported yet lead back to themselves; Route 29's and Cherrygrove's connections north (Route 46, Route 30) are left out.
- `data/maps/NewBarkTown/scripts.inc` has no newline at its end (a harmless assembler warning, from the source).

## Johto decisions

- **The player in Johto is JOEY** (owner decision, 2026-12-03): the same player who travels the whole game, not a new Johto hero (no Ethan, no Red). They keep their name and look: Brendan's sprite in a game begun in Hoenn, Red's in one begun in Kanto. This needs no code; the J1 maps already show the player as they are.

- Source: **smithk200/Gold-And-Silver-Gen-3-Decomp** (Heart & Soul ported onto expansion 1.16.3) to copy from; **Pokémon Heart & Soul (HnS)** as the reference for what is correct. The owner has permission to use both; credit both in `docs/DECISIONS.md` and in commits.
- Local copies of the sources: `~/personal/johto-source/` (on the first computer; clone again on another).
- Import Johto the same way Kanto was imported. Johto gets its own flag/var block (smithk200 reuses Emerald's flag numbers, which would clash).
- HnS's HGSS-era Kanto is imported as well, as a separate Kanto: the Gen 2 story is replayed in full, including its Kanto. The FRLG Kanto stays as the Gen 1 Kanto.
- Size of the job: 413 Gen 2 maps (Johto + HGSS Kanto), 77 new tilesets, 51 HG songs, about 320 object sprites, 575 flags, 63 vars, 287 trainers, about 15 new specials, plus bug_contest.inc, pokegear.c and sliding_puzzle.c. smithk200 changed about 170 of expansion's src files.
- Plan: J1 slice first, then the rest in batches.

Decided: Johto goes between Kanto and Hoenn (Kanto → Johto → Hoenn, owner's choice, 2026-12-03).

## Finished and merged to main

- **Start room** (PR #2): a room before the moving truck, one-way into the truck.
- **Kanto K0** (in main): FireRed builds natively with `tools/build-native.sh --os linux --game firered`; six port problems fixed.
- **Kanto in Emerald** (PR #4): New Game starts in Kanto as JOEY (rival BLUE) in Red's bedroom, skipping Oak. Mom offered the move to Hoenn (moving truck; now Johto, see above). Settings: NEW_GAME_IN_KANTO, NEW_GAME_SKIP_FRLG_GUIDE, NEW_GAME_SKIP_OAK, MOM_MOVES_TO_NEXT_REGION (was KANTO_MOM_MOVES_TO_HOENN). Pallet Town is also reachable from the debug menu (Utilities > Warp, group 37, map 0). Quickstart (SELECT on the title screen) still starts in Hoenn.
- **Region save** (PR #5): a 1 MiB save, 256 sectors. Each slot is 64 sectors: SaveBlock2 1, SaveBlock1 8, PC 32, regions 20 (2 per region), spare 3. Special sectors at 128–131. `gSaveRegions`, `gKantoSave` in `include/region_save.h`. Save layout id 2; old saves are refused (fine with the owner).

## Not done yet, outside Johto

- Kanto M3: badges and VAR_STARTER_MON are shared between regions (badge rule undecided).
- Kanto M4: IS_FRLG choices by region (player sprite, trainers, wild Pokémon, music, region map).
- Kanto M5: a real way into Kanto/out of it (Mom's truck is a test; the owner wants it only at Kanto's end eventually).
- Start room: no way back in; not yet redrawn in Porymap.
- Phase 0B size checks: only S1 is done; S2–S6 are not.

## How the owner likes to work

- To play: `./pokemoninfinite` in the project folder (builds what changed, then starts the game).
- Tests only at merge time: after each change, build it, commit it (noting it is untested) and let the owner try it. Before a PR/merge, run the full set: the Hoenn opening, debug-menu and Kanto replays on the plain and sanitized builds, plus `make check` (about 5 minutes). Re-record replays that are out of date.
- Other reusable references (owner has permission): **Super Emerald** (same expansion version) as the technical model for combining regions; **Crossroads** as the model for keeping full stories.
