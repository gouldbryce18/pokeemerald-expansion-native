# Project status: where we left off

The shared "memory" between the two computers (which documents are ours: `docs/INDEX.md`): Claude Code reads it at the start of a session
and updates it whenever work is committed or a decision is made. Keep it to one screen; the
history is in `docs/JOURNAL.md` and the commits. **Pull before you start, push before you
switch computers.**

Last updated: 2026-12-04: the region table and the same numbers in every region are merged;
next, the big data files split per region.

## In the game

| Region | Maps | State |
|---|---|---|
| Hoenn (Emerald) | Emerald's | expansion's game |
| Kanto, Gen 1 (expansion's FRLG maps, Sevii Islands) | expansion's | New Game starts in Red's bedroom; own trainers, badges, starter. FRLG build-time choices still Emerald's (second pass) |
| Johto + Gen 2 Kanto (from smithk200's port of Heart & Soul) | 397, every one loads and draws | events NOT played through past the opening |

Journey: Kanto → Johto → Hoenn, by Mom (test transitions). Every region follows
`docs/REGION_TEMPLATE.md`. Builds: the PC (x86-64 Linux, in WSL) and the handheld (RG35XXSP,
`make handheld-package`, docs/BUILDING.md); both pass `tools/test-merge.sh`.

## In progress

- Nothing on a branch. Merged into main 2026-12-04 (`feature/region-table`, all 80 merge checks
  passed): every region uses the same flag, var and trainer numbers, which mean
  the region the player is in; the universe's own flags and vars; one save sector a region (16
  regions, save layout 3); the region table `gRegionInfo`; "in region X" for scripts and C; a
  check that a region's maps name only their own (`docs/UNIVERSE_DECISIONS.md`, "The same
  numbers in every region"). Also fixed: Continue on a map with no people crashed.
- Earlier on 2026-12-04: GitHub's checks pass for the PC and the handheld; Johto is frozen; past 32 MB proven; the map folders (room for 16 regions).

## Next (in order)

1. On the device: FIXES H1 (buttons, help text, Select + Start, then a 15-30 minute play).
2. **Scalability** (`docs/reviews/2026-12-04-scalability.md`, all four questions answered):
   the region table is done (above); next the big data files (wild encounters, layouts) split
   per region, and the real heal locations counted (Johto's 47: 22 are used by nothing).
3. Architecture review, what is left: D2 (story play-through tests: review phase 2), A5 (move
   region code into our own files as it is touched). B1 is gone: Johto is frozen (2026-12-04).
   The review: `docs/reviews/2026-12-04-architecture.md`.
4. Gen 1 Kanto's second pass (`IS_FRLG` choices), then Sinnoh to test the template.

Everything known to be broken or untested: `docs/FIXES.md` (the one list).

## Open questions for the owner

- None open.

## Sources and setup

- Johto and Gen 2 Kanto: **smithk200/Gold-And-Silver-Gen-3-Decomp** to copy from, **Pokémon
  Heart & Soul** as the reference; the owner has permission for both (credit in
  `docs/UNIVERSE_DECISIONS.md` and commits). Local copy: `~/personal/johto-source/` on the first
  computer only (clone again on another). Other references with permission: **Super Emerald**
  (combining regions), **Crossroads** (keeping full stories).
- The handheld's SD card in the PC is Windows drive F:; WSL does not see it (copy through
  `C:\temp`). Quit the game, then shut the handheld down from its menu, or the card needs a
  repair (`chkdsk F: /f` as administrator).

## How the owner likes to work

- To play: `./pokemoninfinite` in the project folder (builds what changed, then starts the game).
- Tests at merge time: after each change, build it, commit it (noting it is untested) and let
  the owner try it. Before a merge into main: `tools/test-merge.sh` (about 15 minutes; longer after a clean build). Re-record
  replays that are out of date.
- Explain in plain language; the owner is new to C.
