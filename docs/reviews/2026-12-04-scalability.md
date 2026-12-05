# Review: does it scale to 9 regions? (2026-12-04)

The owner asked to make sure every system scales as regions and data are added. This review
measures each limit today (4 sets in: Hoenn, Gen 1 Kanto with Sevii, Johto with Gen 2 Kanto) and
projects it to all 9 regions. Nothing here is decided until the owner says so.

**The short answer:** memory, size, build time and almost every ID are fine. **Map groups are
not**: at today's rate we run out before Sinnoh is finished. Second, adding a region means
hand-editing about six shared places; that should become a table before region 5.

Projection rule used below: the six regions still to come (Sinnoh, Unova, Kalos, Alola, Galar,
Paldea; Hisui shares Sinnoh's slot or takes the 10th) are assumed about as large as Johto with
Gen 2 Kanto. That overstates some (Alola, Galar) and understates none by much.

---

## 1. Limits we will hit

### 1a. Map groups: 104 of 127 used (critical) — done 2026-12-04

Decided (owner: room for 16 regions, no cap on a region's size, every region the same) and done
on `feature/map-folders`: unsigned bytes, and every region in the same four folders (104 became
13). The record: `docs/UNIVERSE_DECISIONS.md`, "Map folders: the same for every region".

A map is addressed by group and number. The saved warp data (`struct WarpData`, also the last
heal location, the escape and dive warps) and every warp function take them as **signed** bytes
(`s8`, 29 places): a group or map number of 128 or more becomes negative, and
`Overworld_GetMapHeaderByGroupAndId` (which takes `u16`) turns -128 into 65,408 and reads far
outside `gMapGroups`. Group
127 is also unusable (map 0x7F7F is `MAP_DYNAMIC`). So the real limit is **groups 0-126 and
maps 0-126 in a group**, not 255.

| | Today | Per region so far | All 9 regions at that rate |
|---|---|---|---|
| Map groups | 104 of 127 | Hoenn 35, Kanto 41, Johto 28 | ~285 |
| Largest group | 123 maps of 127 (`gMapGroup_Dungeons_Frlg`) | | |
| Maps | 1,333 | ~400 a region | ~3,700 |

**Suggestion (two parts, both needed):**
1. **Widen map group and number to unsigned bytes** (`u8`) everywhere they are stored or passed:
   `WarpData`, `HealLocation`, the warp functions in `overworld.h`, and the places that compare
   with -1. The saved size does not change (a byte is a byte), so old saves stay valid; the two
   sentinels keep their values (0x7F7F dynamic, 0xFFFF undefined). Limit becomes groups 0-254
   (minus group 127 for `MAP_DYNAMIC`) and maps 0-254 a group.
2. **New regions use few, full groups**: ~13 maps a group today; a group holds 254. A rule in the
   region template, e.g. at most 8 groups a region (towns, routes, dungeons, buildings, ...). Six
   regions then take ~48 groups: ~152 of 253 in all, with room left.

Do it before Sinnoh: every map added in a small group now is a group spent.

### 1b. Adding a region edits six shared places by hand — done 2026-12-04
Each region so far added `if Kanto ... else if Johto ...` branches in: the trainer table lookup
(`include/data.h`), the trainer's "beaten" flag (`src/battle_setup.c`), vars and flags storage,
new-game clearing and the slot checks (`src/event_data.c`), the debug menu's flag and var ranges
(`src/debug.c`), and the trainer tables (`src/data.c`). By Paldea each would be a 10-way chain,
and missing one is a silent bug (a flag that does not save, a trainer that re-fights).
**Suggestion:** one region table (`gRegionInfo[REGIONS_COUNT]`: flag block, vars, trainer table
and count, save space, name), filled once per region; the shared code loops over it. Adding a
region becomes one row plus its generated headers. Convert Kanto and Johto now, while there are
two.

### 1c. Heal locations: 90 of 255 (watch) — counted 2026-12-04

Counted: 22 of Johto's 47 were named by nothing (the port's `*_POKEMON_CENTER` duplicates and
five others) and are removed: 67 now (Hoenn and Kanto 42, Johto with Gen 2 Kanto 25). At 25 a
region the six to come bring it to ~217 of 255: it fits; widen to `u16` if a region needs more
than ~35.

Heal location ids are `u8`. Hoenn and Kanto have 43, Johto 47: at Johto's rate the six regions
add ~280, over the limit. **Suggestion:** count only real Pokémon Centers and homes (the
white-out and Fly targets); if it still tops ~240, widen to `u16` (`SaveBlock1` stores the last
one as a `WarpData`, not the id, so the save is unaffected).

### 1d. The test set's run time (watch)
The merge set (`tools/test-merge.sh`) takes about 15 minutes with 16 region replays (first
estimated at an hour; measured 2026-12-04); each region
adds ~5 replays of 10-20 minutes each under the sanitizer and qemu. At 9 regions: ~3 hours.
**Suggestion:** two tiers: a merge runs the opening, the debug menu and the replays of the
regions the change touches; the full set runs nightly on GitHub (it runs the PC's suite there
already).

---

## 2. Limits with room (no action)

| What | Limit | Today | All 9 regions (est.) |
|---|---|---|---|
| Code size (script tag bit, `gba_regions.ld` asserts it) | 32 MB | 3.3 MB; 26.3 MB in the sanitized test build | barely grows: maps and text are data |
| Everything below 4 GB (H12) | ~3 GB above the image's start | 33 MB of code and data | ~100-150 MB |
| Memory in play | 512 MB (H8) | 37 MB on the handheld | pages load as touched: ~same |
| Story flags | 3,072 a region | Johto ~575 | fits |
| Trainers | 1,024 a region | Johto 415 | fits |
| Vars | 256 a region | Johto 63 | fits |
| Regions | 16 (`MAX_REGIONS`; the same numbers in every region, since 2026-12-04) | 3 used | 9 or 10 |
| Region save space | 3,968 bytes a region (1 sector: 2,880 for its own data), 6 spare sectors | Johto ~1 KB | fits; the Day-Care (J1) adds ~300 bytes |
| Map sections | 8,189 (16 bits) | 316 | ~800 |
| Layouts | 65,535 (16 bits) | 1,183 | ~3,000 |
| Object event graphics | 4,096 before the Pokémon bit | 430 | ~1,500 |
| Songs | 65,535 | 481 | ~1,000 |
| Trainer classes | 255 (`u8`) | 124 | ~180 |
| Species, items | expansion's (all of them already) | — | — |
| Build time (clean, GitHub's 4 cores) | — | PC ~4 min, handheld ~2-5 min | ~10 min |
| Past 32 MB (Phase 0B, S1-S6) | none found | 256 MB of filler in front of all data: every test passes on PC and handheld, memory and frame time unchanged | — |

## 3. Data files that grow with every region (tidy, no limit)

`src/data/wild_encounters.json` is one 1.5 MB, 56,000-line file (~3.5 MB at 9 regions);
`data/layouts/layouts.json` (500 KB) and `data/maps/map_groups.json` are single files too. Each
region's import edits all three, which makes changes hard to review and easy to conflict.
**Suggestion:** split per region (`wild_encounters_<prefix>.json` and the like), joined by the
build; do it with the region table (1b), not before.

---

## Questions for the owner
1. ~~1a~~ answered: unsigned bytes, the same four folders for every region (no cap).
2. ~~1b~~ answered 2026-12-04: yes, the region table, converting Kanto and Johto now; with the same
   numbers in every region (owner's choice). Done 2026-12-04 (`UNIVERSE_DECISIONS.md`, "The same
   numbers in every region").
3. ~~1c, 1d~~ answered: count the real heal locations first; no test tiers for now (the merge
   test is ~15 minutes; look again past ~30).
4. 3: first answered yes; then put off (owner, 2026-12-04) until the owner starts on their own
   art, because Porymap edits only the single files (`wild_encounters.json`, `layouts.json`,
   `map_groups.json`): split files joined by the build would lose Porymap's edits. The choices
   then: keep the single files (with a tool showing one region's part), split with a "split
   back" tool and a build check, or split only the wild encounters (`docs/FIXES.md` G3).
