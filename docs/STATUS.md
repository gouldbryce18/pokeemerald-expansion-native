# Project status: where we left off

The shared "memory" between the two computers (which documents are ours: `docs/INDEX.md`): Claude Code reads it at the start of a session
and updates it whenever work is committed or a decision is made. Keep it to one screen; the
history is in `docs/JOURNAL.md` and the commits. **Pull before you start, push before you
switch computers.**

Last updated: 2026-12-04: past 32 MB proven safe (Phase 0B done); the scalability review is
written and waits on the owner; GitHub's checks are being fixed on `ci/handheld`.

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

- **Branch `ci/handheld`**: GitHub's checks made to pass (PC: 64-bit gate and replays;
  handheld: build, package, replays under qemu); current actions (Node 24); the debug menu's
  ROM size readout; the scalability review. Merge when GitHub is green.
- **Branch `feature/map-folders`** (worktree `~/personal/pu-maps`): every region in the same
  map folders, map numbers unsigned (the scalability review, 1a).

## Next (in order)

1. On the device: FIXES H1 (buttons, help text, Select + Start, then a 15-30 minute play).
2. **Scalability** (`docs/reviews/2026-12-04-scalability.md`). Owner, 2026-12-04: room for 16
   regions, every region treated the same, no taking others' updates. Under way on
   `feature/map-folders`: map numbers unsigned, every region in the same four folders.
   Then: the region table (one row a region, in place of six hand-edited places).
3. Architecture review, what is left: D2 (story play-through tests: review phase 2), A5 (move
   region code into our own files as it is touched). B1 is gone: Johto is frozen (2026-12-04).
   The review: `docs/reviews/2026-12-04-architecture.md`.
4. Gen 1 Kanto's second pass (`IS_FRLG` choices), then Sinnoh to test the template.

Everything known to be broken or untested: `docs/FIXES.md` (the one list).

## Open questions for the owner

- The scalability review's questions 2-4 (end of `docs/reviews/2026-12-04-scalability.md`);
  1 is answered (room for 16 regions, every region the same).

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
