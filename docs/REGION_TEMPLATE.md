# The region template

Every region of Pokémon Universe is set up the same way, kept separate from the others. This
page is the checklist: a region is "in" when every line is met. Agreed with the owner on
2026-12-04 (`docs/UNIVERSE_DECISIONS.md`, "The region template"); the architecture review that led to it
is `docs/reviews/2026-12-04-architecture.md`.

Hoenn is Emerald itself and stays as expansion has it; it is the one exception, marked below.
Gen 1 Kanto keeps expansion's own FRLG map names (they are upstream's), but meets the rest.

## Regions and their numbers

A region's number `R` is its value in `enum Region` (`include/constants/regions.h`). Everything a
region owns is in a fixed slot worked out from `R`, so adding a region moves nothing, and a save
stays valid.

| R | Region | Map prefix | Sub-regions |
|---|---|---|---|
| 1 | Kanto (Gen 1, FRLG) | none (expansion's names) | Kanto, Sevii 1-3, 4-5, 6-7 |
| 2 | Johto (the Gen 2 story) | `GS` | Johto, Kanto (Gen 2) |
| 3 | Hoenn (Emerald) | none | — |
| 4 | Sinnoh | to choose | |
| 5-10 | Unova, Kalos, Alola, Galar, Hisui, Paldea | to choose | |

The numbers (all made from `R` by the macros in `include/constants/regions.h`):

| What | Where region R's are | Size |
|---|---|---|
| Story flags | `0x6000 + (R-1)*0x1000` + `0x000`-`0xBFF` | 3072 flags |
| Trainers' "beaten" flags | the same block + `0xC00`-`0xFFF` | 1024 trainers |
| Vars | `0x4100 + (R-1)*0x100` | 256 vars |
| Trainer ids | `R*0x1000` + the region's own number | 1024 trainers |
| Save space | `gSaveRegions.region[R-1]` (`include/region_save.h`) | 2 sectors, 7936 bytes |
| Common part | the last 64 bytes of its save space (`struct RegionCommonSave`): its badges 1-8, "got a Pokémon", starter | the same for every region |
| Map folders (groups) | `gMapGroup_<Region>_Outdoor`, `_Indoor`, `_Dungeons`, `_Special`, appended after the last region's (`tools/universe/map_folders.py`) | 254 maps a folder, then `_2`; 253 folders in all |

Hoenn (R=3) keeps Emerald's flags, vars, trainers and SaveBlock1; its slots are left empty.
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
- [ ] Its flags, vars and trainers' "beaten" flags in its slots above; hidden items' flags in
      its block (a hidden item's flag is counted from the start of the region's block).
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
- [ ] Its own trainer table (`g<Region>Trainers`), ids in its slot; pictures and classes it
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
| Flags, vars in slots | done | done | Emerald's |
| Trainers | own table at 0x1000: done | own table at 0x2000: done | Emerald's |
| Badges, starter, got-a-Pokémon | own (common part): done | own (common part): done | Emerald's |
| Wild, music, region map by region | **build-time FRLG choices** (second pass) | done, music stand-ins | Emerald's |
| Way in and out | Mom's truck (test) | Mom (test) | the truck |
| Import | n/a (expansion's maps) | frozen 2026-12-04: edited by hand | n/a |
