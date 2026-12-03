# Game changes

What this project changes in expansion's game: maps, scripts, story,
gameplay and settings. Port fixes (hardware, pointer width, platform) are
in `UPSTREAM_MODIFICATIONS.md` instead. The GBA ROM build is not kept
(`DECISIONS.md`, 2026-12-03), so these changes need no `PLATFORM_NATIVE`
guard and no `#line`. On an expansion upgrade (`UPGRADING.md`), check every
row still applies.

The first changes (2026-12-02: no intro, no Birch speech, the boy JOEY)
were made under the guard, before this file existed; they are rows of
`UPSTREAM_MODIFICATIONS.md` ("Config 2026-12-02").

| File | What | Why | Date |
|---|---|---|---|
| `data/maps/StartRoom/` (new: `map.json`, `scripts.inc`), `data/maps/map_groups.json`, `data/event_scripts.s` | `MAP_START_ROOM`, alone in a new map group `gMapGroup_UniverseTest` (last, so no Emerald map changes number). Its door mat (x 3 and 4, y 8) has a trigger, while `VAR_LITTLEROOT_INTRO_STATE` is 0, that calls `WarpIntoMovingTruck` | The room a new game starts in, the first map of our own; its door leads into Emerald's opening | 2026-12-03 |
| `data/layouts/StartRoom/` (new: copies of `House1`'s `map.bin`, `border.bin`), `data/layouts/layouts.json` | `LAYOUT_START_ROOM`, a copy of the generic small house (`LAYOUT_HOUSE1`) | So the room can be redrawn (Porymap) without changing Emerald's houses | 2026-12-03 |
| `include/config/general.h` | `NEW_GAME_START_ROOM`, `TRUE` | Switches the start room on and off | 2026-12-03 |
| `src/new_game.c` | `WarpToTruck`: with `NEW_GAME_START_ROOM`, New Game goes to `MAP_START_ROOM` at 4,6 | The start room | 2026-12-03 |
| `src/overworld.c` | `CB2_NewGame`: with `NEW_GAME_START_ROOM`, the new game fades in (`FieldCB_WarpExitFadeFromBlack`, as FRLG's) instead of starting the truck's scene | The truck's scene now starts at the room's door | 2026-12-03 |
| `src/field_special_scene.c`, `include/field_special_scene.h` | New `WarpIntoMovingTruck`: warps to the truck as a new game does (its centre), then runs `ExecuteTruckSequence` on arrival | A plain warp would arrive in a parked truck with its door open | 2026-12-03 |
| `tools/mapjson/mapjson.cpp` | The `emerald` map version keeps Kanto's maps (`REGION_KANTO`) and the `frlg` layouts, except FRLG's 11 copies of maps both games have (the link rooms, Birth Island, Navel Rock: Emerald's are used). Adapted from Super Emerald (`DECISIONS.md`, "Kanto in the Emerald build") | Kanto in the Emerald build (M1) | 2026-12-03 |
| `src/data/tilesets/headers.h`, `graphics.h`, `metatiles.h` | The `#if !IS_FRLG` / `#else` / `#endif` lines are comments: both games' tilesets are in every build (their names do not clash) | Kanto's maps use FRLG's tilesets | 2026-12-03 |
| `src/data/object_events/object_event_graphics.h`, `object_event_graphics_info.h`, `object_event_graphics_info_pointers.h`, `object_event_pic_tables.h`; `src/event_object_movement.c` (`sObjectEventSpritePalettes`) | The `#if IS_FRLG` blocks of FRLG's character sprites and their palettes are in every build | Kanto's characters: without the graphics a map with one crashed on load, without the palettes they were black | 2026-12-03 |
| `data/event_scripts.s` | The FRLG scripts block (`.if IS_FRLG`, the `_Frlg` maps' scripts and FRLG's shared scripts) is `.if TRUE` | Kanto's map scripts | 2026-12-03 |
| `include/constants/flags.h`, `include/constants/vars.h`; new `include/constants/flags_kanto.h`, `include/constants/vars_kanto.h`, `tools/universe/gen_kanto_ids.py` | Expansion's stubs of FRLG-only flags (all 0) are kept but used only by the generator (`#ifdef KANTO_GEN`); the build includes `flags_kanto.h` instead, which numbers each FRLG-only flag `0x960 + (FRLG number - 0x20)`. FRLG-only vars, which had FRLG's numbers (Emerald's vars), are `0x4100 + (FRLG number - 0x4000)` from `vars_kanto.h`. Names both games define stay Emerald's, shared. Run the generator again after a change to `flags.h`, `flags_frlg.h` or `vars_frlg.h` (`flags.h` stops the build if Emerald's flags moved) | Kanto's story needs its own flags and vars: with stubs its hidden items failed to assemble, and its vars would have overwritten Hoenn's | 2026-12-03 |
| `include/global.h` (`struct SaveBlock3`), `src/event_data.c` | `kantoFlags` (284 bytes) and `kantoVars` (512 bytes) at the end of SaveBlock3; `GetFlagPointer` and `GetVarPointer` send Kanto's numbers there, `InitEventData` clears them | SaveBlock1 has 104 bytes left at 64 bits; SaveBlock3 had 1,623, and Emerald's save layout stays as it was | 2026-12-03 |
| `include/config/general.h` | `NEW_GAME_IN_KANTO`, `TRUE`: New Game opens as FireRed does; quickstart (SELECT on the title screen) still begins in Hoenn's start room | The owner's choice (2026-12-03): the game starts in Kanto, the way FireRed starts | 2026-12-03 |
| new `include/universe.h`; `include/global.h` (`struct SaveBlock3`) | `gNewGameRegion`, `IsKantoPlayer()`, `GetRivalNamePtr()`; SaveBlock3 gains `playerRegion` (the region the game began in) and `rivalName` (FRLG keeps it in SaveBlock1, which Emerald's layout lacks). A save from before has 0 there: a Hoenn game | Which game's opening and player a save has | 2026-12-03 |
| `src/oak_speech.c` | Built when `NEW_GAME_IN_KANTO` too (was `#if IS_FRLG`); the rival's name through `GetRivalNamePtr()` | Oak's speech, naming the player and the rival | 2026-12-03 |
| `src/main_menu.c` | New Game starts `StartNewGameSceneFrlg` with `IS_FRLG \|\| NEW_GAME_IN_KANTO`, setting `gNewGameRegion` to Kanto | The same | 2026-12-03 |
| `src/quickstart.c` | Sets `gNewGameRegion` to Hoenn | Quickstart keeps Hoenn's start (and the replay tests that use it) | 2026-12-03 |
| `src/new_game.c` | `gNewGameRegion` is stored as `playerRegion`; a Kanto game starts in Red's bedroom (`MAP_PALLET_TOWN_PLAYERS_HOUSE_2F`, 6,6); Hoenn's map flags are reset in every game and FRLG's too in a Kanto game; the rival's name is kept across the save clearing with `memcpy` (a Hoenn game has no EOS in it to stop `StringCopy`, which overran the stack) | FireRed's start in the combined game | 2026-12-03 |
| `src/string_util.c` | `{RIVAL}`: a Kanto game's named rival, else GREEN/RED, as FRLG (was `#if IS_FRLG`) | Kanto's text names the rival | 2026-12-03 |
| `src/field_player_avatar.c` | Kanto tables of the player's sprites (Red, Leaf) and their state flags, used when `IsKantoPlayer()`; the rival's sprite follows | A Kanto game's player looks as in FireRed, in either region | 2026-12-03 |
| `tests/smoke/opening_start.replay`, `tests/smoke/expected_debug_menu/screenshots.md5`, `tests/smoke/README.md`; new `tests/smoke/kanto_opening.replay` | The shared opening opens the main menu, then goes back to the title (B) and starts quickstart's Hoenn game (SELECT). Four debug-menu screenshots changed: the game now starts some frames later, so the random number seed differs (a wild Lotad, a townsperson elsewhere); with `NEW_GAME_IN_KANTO` off the old replay passes unchanged. The Kanto opening, to the end of the rival battle, is a replay of its own | The tests keep testing Hoenn's opening | 2026-12-03 |
