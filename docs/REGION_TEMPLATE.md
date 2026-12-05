# The region template

Every region of Pokémon Universe is set up the same way, kept separate from the others. This
page is the checklist: a region is "in" when every line is met. Agreed with the owner on
2026-12-04 (`docs/UNIVERSE_DECISIONS.md`, "The region template"); the architecture review that led to it
is `docs/reviews/2026-12-04-architecture.md`.

Hoenn is Emerald itself and stays as expansion has it; it is the one exception, marked below.
Gen 1 Kanto keeps expansion's own FRLG map names (they are upstream's), but meets the rest.

## Regions and their numbers

A region's number `R` is its value in `enum Region` (`include/constants/regions.h`), 1 to 16
(`MAX_REGIONS`). Every region uses **the same numbers** for its flags, vars and trainers
(`docs/UNIVERSE_DECISIONS.md`, "The same numbers in every region"): a number means the region of
the map the player is on. Each region's data is stored in its own save space, worked out from
`R`, so adding a region moves nothing, and a save stays valid.

| R | Region | Map prefix | Sub-regions |
|---|---|---|---|
| 1 | Kanto (Gen 1, FRLG) | none (expansion's names) | Kanto, Sevii 1-3, 4-5, 6-7 |
| 2 | Johto (the Gen 2 story) | `GS` | Johto, Kanto (Gen 2) |
| 3 | Hoenn (Emerald) | none | — |
| 4 | Sinnoh | to choose | |
| 5-10 | Unova, Kalos, Alola, Galar, Hisui, Paldea | to choose | |

The numbers (`include/constants/regions.h`), the same in every region:

| What | Numbers | Size |
|---|---|---|
| Story flags | `0x6000`-`0x6BFF` | 3072 flags |
| Trainers' "beaten" flags | `0x6C00`-`0x6FFF`, one per trainer id | 1024 trainers |
| Vars | `0x4100`-`0x41FF` | 256 vars |
| Trainer ids | `0x1000` + the region's own number (0 is no trainer) | 1023 trainers |
| Save space | `gSaveRegions.region[R]` (`include/region_save.h`) | 1 sector, 3968 bytes: flags 512, vars 512, its own data 2880, common part 64 |
| Common part | the last 64 bytes of its save space (`struct RegionCommonSave`): its badges 1-8, "got a Pokémon", starter | the same for every region |
| Region table | its row in `gRegionInfo` (`src/regions.c`): name, trainer table, battle lines | |
| Map folders (groups) | `gMapGroup_<Region>_Outdoor`, `_Indoor`, `_Dungeons`, `_Special`, appended after the last region's (`tools/universe/map_folders.py`) | 254 maps a folder, then `_2`; 253 folders in all |

The universe (the whole journey: the trainer card, the Union Room, the start menu) has flags
`0x7000`-`0x7FFF` and vars `0x4200`-`0x42FF`, the same wherever the player is, numbered in one
place, `include/constants/universe.h`, and kept in `gSaveRegions.region[0]`.

To reach another region's data: in a script, `useregion REGION_KANTO` before the commands (it
lasts until the script ends, the map changes or `useregion REGION_NONE`); in C, `FlagGetIn`, `FlagSetIn`,
`FlagClearIn`, `VarGetIn`, `VarSetIn` (`include/event_data.h`); in a replay, `region_flag:R:ID`
and `region_var:R:ID`. A map that names another region's flag, var or trainer is refused by
`tools/universe/check_region_names.py` (run by the merge test and GitHub). Shared code that runs
anywhere (whiteout, Fly, the bag, the PC, the region map) names the region it means.

Hoenn (R=3) keeps Emerald's flags, vars, trainers and SaveBlock1; its save space is left empty,
and the region numbers read 0 there.
Flags at 0x4000-0x5FFF are not used: special flags are at 0x4000, the test build's at 0x5000.

## The checklist

**Maps**
- [ ] Every map's id, layout, map section and heal location carries the region's prefix
      (`MAP_GS_NEW_BARK_TOWN`, `LAYOUT_GS_...`, `MAPSEC_GS_...`, `HEAL_LOCATION_GS_...`), so a
      name tells you its region. Not for Hoenn or Gen 1 Kanto (expansion's own names).
- [ ] Its maps are in the four region folders: run `tools/universe/map_folders.py` after the
      maps are in `data/maps/map_groups.json` (in any folder); it files each by its region
      (`map.json`'s `"region"`) and kind (towns and routes, buildings, dungeons, special areas).
      A map reached only from a menu or a game system (the link rooms) goes in
      `gMapGroup_Shared`. The build refuses any other folder name.
- [ ] **Map folders are append-only.** A map is never removed from the middle of a folder, or a
      folder from the middle of the order: saves and test replays hold folder and map numbers.
      A cut map stays as an empty stub (one blank room, no exits in). If numbers do move, run
      `tools/universe/retarget_warp_replays.py` (the debug menu's warps in the replays).
- [ ] Every `map.json` has `"region": "REGION_<NAME>"`; sub-regions are told apart by map
      section (`GetSubregion`, `src/regions.c`).
- [ ] Exits go only to the region's own maps, except its agreed ways in and out. The link check
      (`tools/universe/check_links.py`) passes.

**Story state (in the region's save space)**
- [ ] Its flags, vars and trainers' "beaten" flags in the numbers above; hidden items' flags in
      its block (a hidden item's flag is counted from the start of the block). Its maps name
      only its own (`check_region_names.py`); anything of the whole journey is the universe's.
- [ ] Its breakable rocks and cuttable trees stay cleared: add the region to `REGIONS` in
      `tools/universe/obstacle_flags.py` (a range in its block, 0x6A00-0x6AFF as Kanto's and
      Johto's) and to `check_region_names.py`'s headers, then run the script; the merge test runs
      its `--check`.
- [ ] Its row in the region table (`gRegionInfo`, `src/regions.c`), `keepsOwnData` TRUE.
- [ ] Its own 8 badges. Obedience and HM use go by the badges of the region the player is in.
      Nothing to write: scripts use `FLAG_BADGE01_GET`-`08` as in Emerald, and the flag code leads
      them to the common part of the region the player is in (`src/event_data.c`).
- [ ] Its own starter and "got a Pokémon" flag: likewise `VAR_STARTER_MON` and
      `FLAG_SYS_POKEMON_GET`, in its common part. Its rival's name in its own save space
      (Gen 1 Kanto's is still in SaveBlock1, `GetRivalNamePtr`). Which badge allows which HM is
      still Emerald's everywhere (`src/field_move.c`, an `IS_FRLG` choice: second pass).
- [ ] Anything else saved per place (Day-Care, contests, ...) in the region's save space, never
      in Hoenn's SaveBlock1.

**People and Pokémon**
- [ ] Its own trainer table (`g<Region>Trainers`, in its `gRegionInfo` row), ids from 0x1000; pictures and classes it
      adds, named with its prefix where they clash.
- [ ] Its wild Pokémon (`src/data/wild_encounters.json`, by map), its overworld sprites
      (generated `*_<prefix>.h`), its in-game trades and gifts.
- [ ] Its music: real or a stand-in listed in `docs/MUSIC_PLACEHOLDERS.md`; constants in
      `include/constants/songs_<prefix>.h`.
- [ ] Its region map and Pokédex areas say its name (and the sub-region's).

**Code**
- [ ] Region-specific C code lives in files of its own (`src/<region>.c`, `include/<region>.h`);
      upstream files get only small calls into it, each marked "Pokémon Universe".
- [ ] Code that chose between Emerald and FRLG at build time (`IS_FRLG`) chooses by the region
      the player is in, where it matters to that region.

**Source and import** (for a region imported from another project)
- [ ] The source project, its pinned commit and the owner's permission are written in
      `docs/UNIVERSE_DECISIONS.md`.
- [ ] Only what the original game has: the source project's own additions are cut.
- [ ] **While it is being imported** (batch by batch): the import is a tool
      (`tools/universe/`), and our changes to imported maps live in it, never in hand-edited
      output: script changes as patches, map changes as the importer's cut lists. Re-running it
      must give the same files.
- [ ] **Once every map is in, the region is frozen** (owner decision, 2026-12-04, Johto first):
      the imported files become ours and are edited by hand (Porymap or a text editor); the
      import tools are marked retired and refuse to run; the generated files' headers say so.
      Anything more from the source is copied over by hand or by a one-off script.

**Tests and documents**
- [ ] A replay per batch of maps that warps into each one (`tests/smoke/<prefix>_*_maps.replay`),
      and a journey replay into and out of the region.
- [ ] `docs/GAME_CHANGES.md` rows for every change; a section of its own in `docs/FIXES.md`;
      its line in the table at the top of `docs/STATUS.md`.

## Where each region stands

| | Kanto (R=1) | Johto (R=2) | Hoenn (R=3) |
|---|---|---|---|
| Map names | expansion's | `GS` on every name: done | Emerald's |
| Region in each map header | done | done (was Hoenn's) | done |
| Sub-regions | done (Sevii) | Gen 2 Kanto: done | — |
| Flags, vars (the same numbers) | done | done | Emerald's |
| Trainers | own table: done | own table: done | Emerald's |
| Badges, starter, got-a-Pokémon | own (common part): done | own (common part): done | Emerald's |
| Wild, music, region map by region | **build-time FRLG choices** (second pass) | done, music stand-ins | Emerald's |
| Way in and out | Mom's truck (test) | Mom (test) | the truck |
| Import | n/a (expansion's maps) | frozen 2026-12-04: edited by hand | n/a |
