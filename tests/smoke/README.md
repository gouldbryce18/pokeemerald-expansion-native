# Smoke test: the opening, replayed

Gate (d). `opening.replay` drives the native build, headless and
deterministic, from power-on through the opening of Pokemon Emerald and back
from a cold restart: title, New Game, Professor Birch's speech, the truck,
Littleroot Town, the clock, the neighbour, the north exit, Route 101, the
first battle (Treecko against Poochyena), Birch's lab, Save, `restart`,
Continue. It checks game state after every step with `expect` and
`wait-until`, and writes a dump (`key=value` lines) and often a screenshot
after each.

## Running

```
make -f Makefile.native -j"$(nproc)" native BITS=32                 # build/native32/pokeemerald-native
tests/smoke/run.sh build/native32/pokeemerald-native out/            # exit 0 if every dump and screenshot matches

make -f Makefile.native -j"$(nproc)" native BITS=32 SANITIZE=1      # build/native32-san/pokeemerald-native
ASAN_OPTIONS=halt_on_error=0 tests/smoke/run.sh build/native32-san/pokeemerald-native out-san/
```

The same expectations hold at 64 bits; the dumps and screenshots must equal the
32-bit ones (about 30 seconds plain per replay on 32 cores, 2026-10-09):

```
make -f Makefile.native -j"$(nproc)" native BITS=64                 # build/native64/pokeemerald-native
tests/smoke/run.sh build/native64/pokeemerald-native out/
tests/smoke/run_debug_menu.sh build/native64/pokeemerald-native out/
make -f Makefile.native -j"$(nproc)" native BITS=64 SANITIZE=1      # build/native64-san/pokeemerald-native
ASAN_OPTIONS=halt_on_error=0 tests/smoke/run.sh build/native64-san/pokeemerald-native out-san/
ASAN_OPTIONS=halt_on_error=0 tests/smoke/run_debug_menu.sh build/native64-san/pokeemerald-native out-san/
```

`--update` is run on the 64-bit build (`CLAUDE.md` H1). The 32-bit build differs on `25_saved.ppm` only: a cry 2 frames longer in the first battle (`docs/UNIVERSE_DECISIONS.md`, 2026-12-02).

`run.sh` builds nothing. It runs the replay with `--headless --silent
--unthrottled --rtc-fixed 1700000000` and a save file and RTC offset file in
`OUTDIR/work/` (`--save` and `--rtc-offset`: with both given, a headless run
looks for no data directory and reads no settings file, so a replay never
touches the player's per-user directory, `platform/data_dir.h`), then
compares:

- that the run ended at all: after 900 seconds (`SMOKE_TIME_LIMIT` sets
  another number) the game is stopped and the run fails with "the replay did
  not end within ... seconds", since a game that no longer runs frames never
  reaches its script's next step and would hang the gate (`lib.sh`;
  `docs/DECISIONS.md`, 2026-11-29);
- every dump with `expected/<name>.txt`, fact by fact; the `frame` fact is
  left out (it counts this build's timing, which any change to the engine
  shifts, and nothing depends on it);
- every screenshot with `expected/screenshots.md5` (the PPMs stay in
  `OUTDIR/work/`; compare two by eye after converting to PNG);
- the save round trip: `player_name`, `map`, `party0_species` and
  `party_count` in `25_saved.txt` (dumped just after the save) against the
  same four in `27_continued.txt` (after the restart and Continue);
- the game's stderr for sanitizer reports, which fail the run unless a line
  of `sanitizer-known.txt` (if there is one) matches.

The plain and the sanitized build must produce the same dumps and the same
screenshots: the expectations are shared. A difference between them is a
bug (undefined behaviour that the two builds compile differently).

Takes about 30 seconds plain and a minute sanitized.

## Updating the expectations

When the game's behaviour changes on purpose (a new expansion, a fix that
changes what is drawn), run the plain build once with `--update`, read the
diff of `expected/` in git, and commit it:

```
tests/smoke/run.sh build/native32/pokeemerald-native out/ --update
git diff tests/smoke/expected/
```

`--update` refuses to write from a run that failed. Then run the sanitized
build without `--update`: it must agree.

## The script

The format is documented in `platform/replay.h`; a few things matter when
editing `opening.replay` (its first nine steps are `opening_start.replay`, included):

- `wait-until FACT=VALUE max N` waits for a fact of the game
  (`platform/inspect.h` lists them: `callback2`, `task_first`, `task_last`,
  `tasks`, `map_name`, `pos`, `in_battle`, `controls_locked`, ...). The
  script uses no fixed frame counts except `wait N` after a state change that
  the facts do not show: a key pressed in the frame a screen becomes ready is
  lost (the naming screen after its fade, a map's arrival script that locks
  the controls a few frames after the map is up, a turn on the spot before an
  `A`). Those waits are commented.
- `mash KEYS until FACT=VALUE max N` presses over and over, for dialogue
  whose number of pages the script should not count. Text prints faster with A
  held, so a mash holds the key for 4 frames of every 8. It stops when the fact
  holds and leaves the keys up for one frame, so that the next `press` is new.
  Do not mash through a yes/no question whose answer you care about: A is
  Yes. The script mashes up to the question (`task_last=Task_HandleYesNoInput`)
  and answers it.
- Walking: `hold DIR`, `wait-until pos=X,Y`, `release DIR`. The map
  position is updated when a step starts, so the step in progress finishes
  after the release.
- `restart` ends the process (shutting every module down, which flushes the
  save) and starts the same executable again with the same arguments plus
  `--resume-at LINE`, so the script goes on after the `restart` line. Why a
  re-exec and not the in-game soft reset: a soft reset (A+B+Start+Select)
  only reinitialises RAM, so it cannot show that the game starts from the save
  file alone, which is what a player's switch-off and switch-on does.
  `--rtc-fixed` is advanced by the time that has passed, so the clock does not
  run backwards across the restart. After a restart the frame counter starts
  from 0 again, so a `frame N` after `restart` is a parse error (use `wait`).
  `--rtc-fixed` also makes the clock start at UTC with no host time zone
  (run.sh sets `TZ=UTC` too). Every `wait N` in the script has its reason in a comment.

## Before the save blocks exist

`opening_start.replay` begins with four `expect` lines at frame 1, before the game has set up its
save blocks: `flag:2144=0`, `var:16384=0`, `player_name=none` and `map=none`. They fail if a fact
that reads a save block dereferences NULL (`inspect.c`, `read_fact`) or gives a different pre-boot
value. Both `run.sh` and `run_debug_menu.sh` run them, as the first lines of the script they include.

## The key sequence

The player is the boy JOEY, named by New Game (no speech, no naming screen; `docs/UNIVERSE_DECISIONS.md`, 2026-12-02). The names are `opening.replay`'s dump names.

| Step | Keys | Waits for |
|---|---|---|
| `01_title` | none | the title screen's "press start" phase (`Task_TitleScreenPhase3`); no intro (`SKIP_INTRO`) |
| `02_main_menu` | START | the main menu (a fresh save has New Game and Options) |
| `03_start_room` | A (New Game): no speech (`NEW_GAME_SKIP_BIRCH`) | `CB2_Overworld` in `MAP_START_ROOM` at 4,6, the boy JOEY (`NEW_GAME_START_ROOM`, docs/GAME_CHANGES.md) |
| `05_truck` | hold DOWN onto the door mat | `CB2_Overworld` in `MAP_INSIDE_OF_TRUCK`, its scene running (`WarpIntoMovingTruck`) |
| (truck) | RIGHT | the controls, then `MAP_LITTLEROOT_TOWN` |
| `06_house` | A mashed through Mom's arrival scene | `MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F` and its scripts |
| `07_clock_set` | UP to the stairs, LEFT to (5,2), UP, A; on the clock: A, then UP (Yes), A | `CB2_WallClock`, the confirmation, Mom's visit |
| `08_mom_tv`, `09_outside` | RIGHT, DOWN | Mom's TV scene; `MAP_LITTLEROOT_TOWN` again |
| `10_may_2f`, `11_met_may` | RIGHT to the neighbour's door (14,9), UP; upstairs, DOWN, RIGHT, RIGHT again, A on the Poke Ball at (5,4) | the scenes; `town_state=1` |
| `13_outside_again`, `14_warned` | down and out, LEFT to x=11, UP to the north exit | the little girl's warning, `town_state=2` |
| `15_route101`, `16_birch_chase` | UP onto Route 101 | Birch's "Help me" scene |
| `17_starter_screen`.. (`19b_battle` is mid-battle) | LEFT to (7,15), UP, A on the bag; on the screen LEFT (Treecko), A, A (Yes) | `CB2_StarterChoose`, the confirmation, `in_battle=1`, Treecko (species 252) in the party |
| `20_battle_end` | A mashed (FIGHT, first move, ...) | `in_battle=0` |
| `21_lab` .. `23_lab_free` | A mashed through Birch's thanks; B at "give a nickname?" (No); A at "go see your rival?" (Yes) | the lab, both questions (`task_last=Task_HandleYesNoInput`), the controls |
| `24_start_menu`, `25_saved` | START, DOWN x3 (SAVE), A, A mashed through the prompts | `task_last=Task_ShowStartMenu`; the controls again; `save_counter=1`, `flash_dirty_writes` > 0 |
| `restart` | | a new process |
| `26_continue_menu`, `27_continued` | START, A (Continue is first) | the title, the main menu, `CB2_Overworld`; the same name, map and Pokemon |

## Why not the title screen's "SEL: New Game"

`src/quickstart.c` starts a new game from the title screen with SELECT,
skipping the speech, the naming screen and the truck, with a random gender and
a default name. The gate went through the normal menu path instead, so that
those screens run, which is where the platform's bugs were.

Since 2026-12-03 it does use it: New Game opens in Kanto as FireRed does
(`NEW_GAME_IN_KANTO`, `include/config/general.h`), and quickstart's new game is
the one that begins in Hoenn. The main menu is still opened (`02_main_menu`);
B goes back to the title and SELECT starts the game. Hoenn's speech and naming
screen had been skipped since 2026-12-02 (`NEW_GAME_SKIP_BIRCH`) anyway.

# Gate (e): the debug menu, driven natively

`debug_menu.replay` plays the first steps of the opening (the shared
`opening_start.replay`, included with `include`), stands in Littleroot Town and
drives expansion's own debug menu (`DEBUG_OVERWORLD_MENU`, hold R and press
Start) exactly as a player would: list menus with A and B, numeric entries with
the D-pad (UP and DOWN change the digit under the cursor by its place value,
LEFT and RIGHT move to the next digit). It uses no cheat of ours. After the
save and Continue it leaves the menu for the battle with the rival on Route
103, on foot ([below](#the-rival-on-route-103-a-battle-started-by-a-script)),
and then plays the menu's five on/off entries on Route 102, each beside the
same keys with the entry the other way, and how long they last: a second
save and restart, and a soft reset
([below](#the-five-onoff-entries-of-flags--vars-on-route-102)).

```
tests/smoke/run_debug_menu.sh build/native32/pokeemerald-native out/            # exit 0 if every dump and screenshot matches
ASAN_OPTIONS=halt_on_error=0 tests/smoke/run_debug_menu.sh build/native32-san/pokeemerald-native out-san/
tests/smoke/run_debug_menu.sh build/native32/pokeemerald-native out/ --update   # after a deliberate change
```

It shares `lib.sh` with `run.sh`: the expectations are in
`expected_debug_menu/` (dumps compared minus `frame`, screenshot md5s), sanitizer
reports in stderr fail it, and what was saved (`14_saved`) must be what Continue
loads after the restart (`15_continued`: name, map, party, PC box; the replay also
expects the lead's extras and moves before the save and after Continue). 53
seconds plain on the 32-bit build and 43 on the 64-bit (measured on 32 cores,
2026-11-29; 34 before the five entries' steps, 29 before the rival's). Both builds must produce the same dumps and screenshots.

What it does, in order:

| Step | What | Checked by |
|---|---|---|
| Flags & Vars | sets flag 2144 (`FLAG_SYS_POKEMON_GET`, which puts POKeMON on the Start menu), sets var 16384 (`VAR_TEMP_0`) to 7, toggles all badges (so the level-100 lead obeys) | `flag:ID`, `var:ID` |
| Give item | Charizardite X 293 (Mega Stone), Normalium Z 357 (Z-Crystal), Grass Tera Shard 783, Ability Capsule 79, Dynamax Candy 108 x3, Z-Power Ring 704 | `bag_item_count:ID`, the bag screenshots |
| Give Pokemon, phase A | Treecko 252 L100 (generation 3), Bulbasaur 1 (1), Chikorita 152 (2), Vulpix-Alola 961, Meowth-Galar 974 (basic give), Tauros-Paldea-Combat 1402 (complex give: shiny, Dynamax level 10, Gigantamax factor, Tera Grass) | `party_count`, `party_species:N`, `party_name:N`, `party_level:N`, `party_extras:N` |
| Party full | Venusaur 3 (complex give, Gigantamax factor) and Charizard-Mega-X 907 go to PC box 1 | `pc_box0_count`, `pc_box_species:0` |
| Display | Start, POKeMON, the summary screen of each member (screenshot each), Start, BAG (items and key items pockets) | `summary_species`, `party_slot` |
| Battle | Trainers > Trainer 1 = 10, Try Battle: a real trainer battle with the party as it is; A through the intro to the player's choice (`battle_main=HandleTurnActionSelectionState`, screenshot: `a_battle`, `b_battle` differ by the lead), then mashed to the end | `in_battle` transitions, no crash |
| Phase B | Party > Clear Party, then Turtwig 387 (complex give: shiny, move 1 Tackle, Dynamax 10, Gmax factor, Tera Grass; `party_extras:0`, `party_move:0:M`), Snivy 495 (5), Chespin 650 (6), Rowlet 722 (7), Grookey 810 (8), Sprigatito 1289 (9); display and battle again | as above |
| Save | Save, `restart`, Continue | the same party, PC box, bag, flag and var |
| The rival | Flags & Vars > Set Var XYZ: var 16417 (`VAR_REPEL_STEP_COUNT`) to 250; Utilities > Warp to map warp: group 0, map 10, warp 3, the door of Oldale Town's Mart; then on foot, north onto Route 103 and through its tall grass to the rival, A; the battle her script starts (the lead's Tackle against her Torchic, `c_battle`), and the rest of her script after it | `map_name`, `pos`, `in_battle`, `battle_main`; afterwards the trainer's flag (`flag:1812`), `flag:130`, `flag:723`, `flag:979`, `var:16516`, `var:16583` |
| The assertion screen | Collision OFF on, east over Route 103's water to column 26 and south off the map: eight tiles past the edge expansion's `assertf(connection)` fails and its screen comes up; START goes on | `io:0` (DISPCNT: 0x0100 while the screen shows, 0x7F60 before and after), `pos` (26,28: the failed step is not recorded) |
| The five on/off entries | Flags & Vars: Collision OFF off again, the Repel ended (var 16417 to 0), Encounter OFF, Trainer See OFF, Catching OFF on, Bag Use to VS Trainers; three Poke Balls; Warp to map warp onto Route 102; then on foot past Rick unseen, 75 steps in tall grass without a wild Pokemon, into the trees with Collision OFF, the same keys to a wild Pokemon and a refused ball, Rick's battle with the bag refused, Calvin's with a ball thrown | `flag:16508` to `flag:16511`, `var:16639`, `pos`, `in_battle`, `script_running`, `callback2`, `bag_item_count:1`, the trainers' flags (`flag:1895`, `flag:1598`) |
| How long they last | all four flags on and Bag Use at Active, north to one tile past the map's top edge, Save, `restart`, Continue; then Collision OFF on and Bag Use to Inactive, A+B+START+SELECT, Continue | after each Continue the four flags 0 and `var:16639` the saved 2; `save_counter=2`; `pos` 33,-1; on the sanitized builds, no report from the map view saved and loaded out there |

The numeric entries are checked as they are made: `debug_input` is the number on
the entry's screen, `debug_step` its step, so `expect debug_input=1289` proves
the D-pad sequence and `wait-until debug_step=1.0` that the confirmed number was
taken before the next key is sent.

Two replay commands exist for this script: `include FILE` (the lines of FILE
replace the line, before parsing; line numbers in messages and for `restart` are
those of the expansion, which is written to `OUTDIR/work/expanded.replay`) and
`press KEYS times N`. A failed command also leaves the screen in
`OUTDIR/work/failed.ppm`.

Limitation: a fact that does not exist (or an argument out of range) is found when the
command runs, not when the script is parsed.

One fact reads the hardware's side and not the game's variables: `io:N`, the
I/O register number N (the halfword at 04000000h + 2N) as the game last
wrote it. The assertion screen is seen through it.

The summary screen's own state is static in expansion's code, so
`summary_species` is the party menu's slot at the time the summary was opened
(moving to another Pokemon inside the summary screen is not followed; the script
opens each member from the party menu).

## The rival on Route 103: a battle started by a script

The two battles of the phases are started by the debug menu's Try Battle,
which sets the battle's parameters in C. Every trainer of the game is started
by a script's `trainerbattle` command instead, whose arguments
`src/battle_setup.c` reads out of the script (`TrainerBattleLoadArgs`): the
trainer, the texts, and where the script goes on afterwards. At 64 bits that
reading was wrong until 2026-11-19, and the first such battle of the game, the
rival on Route 103, closed it, while both replays passed
(`docs/DECISIONS.md`, 2026-11-19 and 2026-11-29). The replay's last step is
that battle:

- The debug menu brings the player there and no further. Set Var XYZ gives a
  Repel's 250 steps, so the tall grass on the way starts no wild battle (the
  lead is level 100, and a Repel keeps away what is below the lead's level);
  Warp to map warp goes to a door of Oldale Town, the nearest warp, since
  Route 103's only one is across the water.
- From the door the keys are a player's: the walk (`hold`, `wait-until pos`),
  A on the rival, A through her script's two speeches into the battle, A
  through the battle, A through what her script says and does after it.
- What shows that the arguments were read: the battle starts and ends (the
  64-bit build before the fix ends in a segmentation fault at this A), the
  flag of the trainer the command names is set (`flag:1812`,
  `TRAINER_MAY_ROUTE_103_TREECKO`), and the script went on behind the command
  to its end, which hides the rival (`flag:723`), sets
  `FLAG_DEFEATED_RIVAL_ROUTE103` (`flag:130`), `VAR_BIRCH_LAB_STATE` to 4
  (`var:16516`) and `VAR_OLDALE_RIVAL_STATE` to 1 (`var:16583`), and shows
  her in Oldale Town (`flag:979` cleared).

Not covered here: a trainer who sees the player and speaks first (the intro
speech; Rick, in the next section, is one), a double battle and a rematch;
`test/trainer_battle_args.c` checks that every argument of the command is
read at its place in the script.

## The five on/off entries of Flags & Vars, on Route 102

Collision OFF, Encounter OFF, Trainer See OFF, Catching OFF and Bag Use end
the Flags & Vars list. The native build assigns their flags and variable
(`docs/DECISIONS.md`, 2026-11-29: four special flags, 16508 to 16511, which
no save holds, and the save variable 16639), and the replay shows each doing
what it says, beside the same keys doing the ordinary thing with the entry
the other way:

- First expansion's assertion screen, on Route 103 where the rival stood:
  Collision OFF on, east over the water to column 26, south off the map. At
  the step onto y=29 `CameraMove`'s `assertf(connection)` fails and the
  screen is up: `io:0`, DISPCNT, reads 0x0100 (mode 0, BG0 alone) where the
  overworld has 0x7F60. START goes back to the game. There is no screenshot
  of the screen, which prints two return addresses that differ from build
  to build; `18b_assertion_screen` is its dump. Until 2026-11-29 the game
  stopped here. Afterwards `pos` is 26,28: the step that failed is not
  recorded, and the record stays one tile behind the player until the warp
  below.
- The debug menu switches Collision OFF off again, ends the Repel of the
  rival's walk (so that nothing but
  Encounter OFF keeps the grass quiet), switches Encounter OFF, Trainer See
  OFF and Catching OFF on and Bag Use to VS Trainers, gives three Poke
  Balls, and warps to Route 102: map 17 has no warp, and the game then puts
  the player at the middle of the map, (25,10).
- Trainer See OFF: south through the two tiles Bug Catcher Rick looks at, to
  the tile in front of him. Nothing happens (`21_unseen`). Later, with the
  entry off, he sees the player at the first of those tiles (`24_seen`).
- Encounter OFF: 75 steps to and fro in the row of tall grass east of him,
  three tiles west and back until the trees at its end stop the player, by
  time (`hold KEYS for N`), not by position. No wild Pokemon. With the entry
  off the same keys (72 steps, from the row's east end) meet one, at
  whichever step the game chooses; the keys
  of the rest of the walk then go to the battle, where LEFT and RIGHT move
  the cursor and nothing presses A, and LEFT and UP put the cursor on FIGHT
  before the script goes on. Bumping into the trees does not count as a
  step: 375 bumps with encounters on started nothing, which is why the walk
  is of real steps and has the second half.
- Collision OFF: the player walks into those trees (`23_in_the_trees`) and
  out; before and after, they stop the player.
- Catching OFF, in the wild battle: the Bag opens (Bag Use is at VS
  Trainers, and this is no Trainer), USE on the Poke Ball is refused
  (`d_ball_refused`), and the three balls are still there.
- Bag Use at VS Trainers, against Rick: BAG is answered "Items can't be used
  now." and `callback2` stays the battle's (`e_bag_refused`). Rick has two
  Pokemon: after the first faints the script answers "Will you switch your
  Pokemon?" with B.
- Catching OFF off and Bag Use at Inactive, against Youngster Calvin: the
  Bag opens and USE throws the ball, which the Trainer blocks
  (`f_ball_blocked`), so that the result does not depend on a catch. USE on a
  ball, refused or thrown, is the path that ended the game with a
  segmentation fault until 2026-11-29 (`docs/DECISIONS.md`).
- How long they last: all four flags on and Bag Use at Active, north
  through Calvin and the trees to one tile past the map's top edge, Save,
  `restart`, Continue (the intro left with A): the flags are off and Bag Use
  as saved. Out there the map view a save keeps starts before
  `sBackupMapData`; until 2026-11-29 the save read, and Continue wrote,
  outside the array, which the sanitized builds report. Then Collision OFF on and Bag Use to Inactive, unsaved, and the
  soft reset, A+B+START+SELECT, which froze the game until 2026-11-29: after
  Continue the flag is off and Bag Use is the saved Active.

Not covered: Bag Use at Active in a battle, Trainer See OFF with a trainer
who walks or turns, and what a whiteout resets (`test/debug_toggles.c`
calls the function a whiteout calls).

# Gate (h): a save carried between the 32-bit and the 64-bit build

`run_cross_width.sh` plays the first half of the opening on one build and the
second half on the build of the other width, from the save file the first
wrote, as a player moving the cartridge's save between the two would. The
64-bit build lays out `SaveBlock1` differently (two members hold pointers), so
the second build converts the save when it loads it (`platform/save_convert.h`;
`docs/DECISIONS.md`, "Gate (h) is a platform-side save converter").

```
make -f Makefile.native -j"$(nproc)" native BITS=32
make -f Makefile.native -j"$(nproc)" native BITS=64
tests/smoke/run_cross_width.sh build/native32/pokeemerald-native build/native64/pokeemerald-native out/   # the gate
tests/smoke/run_cross_width.sh build/native64/pokeemerald-native build/native32/pokeemerald-native out/   # the way back

make -f Makefile.native -j"$(nproc)" native BITS=64 SANITIZE=1
ASAN_OPTIONS=halt_on_error=0 tests/smoke/run_cross_width.sh build/native32/pokeemerald-native build/native64-san/pokeemerald-native out-san/
```

The arguments are FROM, TO and OUTDIR. Each step runs in its own directory of
`OUTDIR/work/`, with its own copy of the save file:

| Step | Build, script | Checked |
|---|---|---|
| `from/` | FROM, `opening.replay` cut just before its `restart` (a copy in the directory, with the file it includes) | exit 0, no sanitizer report, dumps `01_title` .. `25_saved` and their screenshots as in `expected/`, the save file's header names FROM's width and layout 1 |
| `to/` | TO, `opening.replay` with `--resume-at` the `restart` line and `--rtc-fixed` advanced as `restart` advances it | `26_continue_menu` and `27_continued` and their screenshots as in `expected/`; `player_name`, `map`, `party0_species` and `party_count` of `27_continued` equal to FROM's `25_saved`; stderr says the save was converted; the file is unchanged (a conversion is not a game write) |
| `headerless/` | TO, no replay, `--frames 60`, on the save without its 28-byte header | refused at start: exit status 1, stderr says the file has no save header and looks like an emulator or cartridge save, the file unchanged |
| `other/` | TO, no replay, `--frames 60`, on the save with its header's layout id patched to 2 | refused at start: exit status 1, the refusal on stderr, the file unchanged |
| `busy/` | FROM, no replay, in the background on a copy, until `/proc/locks` shows FROM's process holds `pokeemerald.sav.lock`; then TO, `--frames 60`, on the same file with a clock file of its own; then FROM killed with SIGKILL and TO again | TO refused at start while FROM runs: exit status 1, stderr the one line that another instance holds the save, naming it, and nothing started before the lock (TO's clock file not created, no temporary file); FROM ended by the SIGKILL; TO then starts (exit 0) and creates its clock file, since the system dropped the lock with FROM; the save unchanged |
| `again/` | TO, `cross_width_save.replay`: Continue, save, `restart`, Continue | the replay's `expect`s (one save before, two after); the header now names TO's width; `28_saved_again` and `29_continued_again` agree and show the scene of `27_continued` |

Between them FROM and TO must write every dump and screenshot of
`expected/`. The `restart` line is found from the expansion FROM wrote
(`from/expanded.replay`, the cut script with its include expanded, ends just
before it) and checked against the one TO wrote. A file without the header is
never converted or taken for either layout (`docs/DECISIONS.md`, "Decisions on a code
review's open questions", decision 2), which
`headerless/` checks; one game per save is decision 3 (`platform/save_lock.h`),
which `busy/` checks with two real processes of different widths (the unit
tests check it with forked children).

43 seconds plain from 32 to 64 bits (measured on 32 cores, 2026-10-09).

## Across operating systems: `run_cross_os.sh`

The Linux and the Windows 64-bit builds lay the save out alike (MinGW's
bit-fields are GCC's on Linux with `-mno-ms-bitfields`, `platform/target.mk`),
so a save moves between them with nothing converted. `run_cross_os.sh` checks
it in three stages, each on the directories the stage before it wrote, since
the builds run on two machines; `.github/workflows/windows.yml` runs all
three stages in one job (the Linux ones in WSL), so no directory leaves it. The steps are `run_cross_width.sh`'s
(`save_steps.sh` holds them for both scripts):

```
tests/smoke/run_cross_os.sh save build/native64/pokeemerald-native out/save                                       # Linux
tests/smoke/run_cross_os.sh load build/native64-windows/pokeemerald-native.exe out/save/work/from out/load         # Windows, Git Bash
tests/smoke/run_cross_os.sh back build/native64/pokeemerald-native out/save/work/from out/load/work/again out/back # Linux
```

| Stage, step | Build, script | Checked |
|---|---|---|
| `save`, `from/` | Linux, as `run_cross_width.sh`'s `from/` | the same, and the layout tag {64,1} |
| `load`, `to/` | Windows, as `to/` | the same, except that nothing is said about the save on stderr (it is not another build's, so it is not converted) |
| `load`, `other/` | Windows, as `other/` | the same |
| `load`, `again/` | Windows, `cross_width_save.replay` | as `again/`, with the layout tag still {64,1} and nothing said about the save |
| `back`, `back/` | Linux, `cross_os_back.replay`: Continue on the save `again/` wrote | the replay's `expect`s (two saves); `player_name`, `map`, `party0_species`, `party_count` and `save_counter` of `30_continued_back` equal to Windows' `28_saved_again`; the scene of `27_continued`; nothing said about the save; the file unchanged |

# Kanto's and Johto's replays

Four replays play Kanto and Johto. They are run on their own (the command is in each file's header; exit 0 when every `expect` held), plain and sanitized; no expected dumps are kept for them yet.

- `kanto_opening.replay`: New Game (no Oak's speech, `NEW_GAME_SKIP_OAK`: the boy JOEY in Red's bedroom), Pallet Town, Oak's lab, Bulbasaur, the rival battle to its end, then a save, a cold restart and Continue: Kanto's story flag and var (kept in Kanto's region space, `include/region_save.h`) come back from the save file.
- `kanto_to_johto.replay`: New Game, downstairs, Mom's talk of the move to Johto (`MOM_MOVES_TO_NEXT_REGION`), YES, and JOEY in bed in New Bark Town's bedroom with Johto's story not begun.
- `kanto_to_hoenn.replay`: the whole journey so far, Kanto → Johto → Hoenn: as `kanto_to_johto.replay`, then New Bark Town's clock, Mom's intro downstairs, Mom's talk of the move to Hoenn, YES, Emerald's moving truck, and Littleroot's arrival up to Mom's house in Hoenn, still JOEY.
- `johto_j5j8_maps_1.replay`, `johto_j5j8_maps_2.replay`: the same for J5-J8's 88 maps (Route 35 to Blackthorn; m01-m44 and m45-m88; two files because one replay may hold at most 2,048 commands, REPLAY_MAX_COMMANDS).
- `johto_j9_maps.replay`: the same for J9's 21 maps (Routes 26-27, Tohjo Falls, Victory Road, Indigo Plateau and the Pokémon League; m01-m21).
- `johto_j10_maps.replay`: the same for J10's 40 maps (Bellchime Trail, Tin Tower, Routes 47-48, Cliff Cave, the Embedded Tower, the Safari Zone, Route 28, Mt. Silver; m01-m40).
- `gs_kanto_overlap.replay`: Gen 2 Kanto (smithk200's Pallet Town, Route 1, Viridian City, Route 22) beside FRLG Kanto's maps of the same names: warps into each Gen 2 map, walks out of five Gen 2 buildings (Gen 2 Pallet/Viridian expected) and two FRLG ones (FRLG's expected).
- `gs_kanto_k2_maps.replay`: warps into each of Gen 2 Kanto K2's maps (Route 2 to Lavender; m01-m52, no m16: Route 4's Pokémon Center, the port's own, was cut).
- `gs_kanto_k3_maps_1.replay`, `gs_kanto_k3_maps_2.replay`: the same for K3's 71 maps (Routes 5-8, Saffron, Vermilion, Celadon, Routes 11, 12, 16, the S.S. Aqua; m01-m36, m37-m71).
- `gs_kanto_k4_maps.replay`: the same for K4's 22 maps (Routes 13-15, 17-21, Fuchsia, Cinnabar, the Seafoam Islands with Blaine's Gym; trainer sight off; m01-m22).
- `johto_j3j4_maps.replay`: the same for J3/J4's 44 maps (Azalea and Goldenrod; m01-m44).
- `johto_j2b_maps.replay`: the same for J2b's 18 maps (Route 32, Route 46, Ruins of Alph, Union Cave, Dark Cave; m01-m18).
- `johto_j2_maps.replay`: Johto J2a's 15 new maps, each reached with the debug menu's warp and screenshotted (m01-m15), to see that each draws and its scripts start without a crash.
- `johto_j1.replay`: Johto's first slice, from a quickstart Hoenn game and the debug menu's warp to New Bark Town, to the end of Silver's first battle (its header says what it does).
