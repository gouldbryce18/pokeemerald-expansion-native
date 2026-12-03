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
