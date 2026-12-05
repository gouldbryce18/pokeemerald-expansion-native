# Review, phase 1: architecture and organization (2026-12-04)

The owner asked for a major review; phase 1 covers how the whole project is put together and
organized. This is the review as it stands, for discussion: nothing here is decided until the
owner says so, and nothing has been changed yet.

**Where things stand:** 1,333 maps in 104 map groups, in four sets: Hoenn (Emerald's), Gen 1
Kanto (FRLG's, with the Sevii Islands), Johto and Gen 2 Kanto (from smithk200's port). Every
map loads and draws. Johto's and Gen 2 Kanto's events have not been played. Six regions
(Sinnoh to Paldea) have not been started.

The findings are in four parts, most important first within each. Each one says what we found,
why it matters, and a suggestion.

---

## A. The region design (the most important part)

### A1. Each region was built differently; there is no common template
Today:

| | Hoenn | Gen 1 Kanto | Johto + Gen 2 Kanto |
|---|---|---|---|
| Maps from | Emerald | expansion's own FRLG maps (`*_Frlg`) | smithk200's port, by `import_gs.py` |
| Map names | `MAP_*` | `MAP_*` (FRLG's names) | `MAP_*`, or `MAP_GS_*` where a name clashed |
| Region tag | `REGION_HOENN` | `REGION_KANTO` | `REGION_JOHTO` for both |
| Story flags/vars | Emerald's, in SaveBlock1 | Kanto block (`gen_kanto_ids.py`) | Johto block (`gen_johto_ids.py`) |
| Trainers | Emerald's table | **shares Emerald's table** | own table (`gJohtoTrainers`) |
| Save space | SaveBlock1 | region save, Kanto's sectors | region save, Johto's sectors |
| Badges, starter | Emerald's | **shared with Hoenn** (FIXES 3) | own |

Each worked for its own case, but with six regions to go, every new region would invent its
own answers again.
**Suggestion:** write a one-page "region template" (a checklist every region must meet: map
groups, region tag, map sections, flag/var block, trainer table, badges, save space, music,
heal locations, the way in and out). Then bring Gen 1 Kanto up to it (its own trainers and
badges: Kanto M3/M4, already on the list) before starting Sinnoh.

### A2. Gen 2 Kanto has no identity of its own
It is tagged `REGION_JOHTO` (FIXES 13d), so the region map, Pokédex areas and anything else that
asks "which region is this?" will say Johto. And only 85 of its and Johto's 397 maps carry the
`GS_` prefix: just the ones whose names happened to clash. `MAP_ROUTE21` is Gen 2's Route 21
while `MAP_ROUTE21_NORTH` is FRLG's; `MAP_GS_PALLET_TOWN` is Gen 2's while `MAP_PALLET_TOWN` is
FRLG's. Nobody can tell from a name which game a map belongs to.
**Suggestion:** decide (a) whether Gen 2 Kanto is a sub-region of Johto or of Kanto (Kanto
already has sub-regions for Sevii), and (b) whether every imported map gets its source's prefix,
not only the clashing ones. (b) is a big rename, which only gets bigger, so if we do it, do it
now.

### A3. The map-number budget will run out
Maps are addressed by group and number, each one byte: at most 255 groups. We use 104 for four
sets; Gen 2 alone took 28. Six more regions at that rate need roughly 150-200 more groups,
around the limit. Also, a map's group and number are stored in saves and used by the test
replays: when we removed Route 4's Pokémon Center, every later map in its group moved, and we
had to renumber the replays (a save made there would have pointed at the wrong map).
**Suggestions:** (1) a rule: map groups are append-only; a cut map is left in place as an
unused stub, never removed from the middle. (2) Fewer, bigger groups for new regions (a group
can hold 255 maps; our largest has 123). (3) Make replays find maps by name, not number.

### A4. The flag-number budget is tight
Story flags are numbered 0 to 0x3FFF (0x4000 up are special). Emerald and its daily flags use
up to 0x95F, Gen 1 Kanto 0x960-0x123F, Johto 0x1240-0x1B7F and Johto's trainers up to 0x1EDE.
That leaves about 8,400 numbers for six regions; Johto with Gen 2 Kanto took about 3,200.
Vars are fine (plenty of room above 0x4300).
**Suggestion:** decide before Sinnoh: either give each region a fixed budget now (about 1,400
each, which may be too few), or change flags to be counted within their region (a bigger change
to how flags are looked up, but it removes the limit).

### A5. Our game code is spread thinly through upstream files
91 upstream source files carry our changes ("Pokémon Universe" comments); our own files
(`src/johto.c`, `src/regions.c`, `src/bug_contest.c`, ...) hold only part of the work. That
makes each expansion upgrade harder, and it is hard to see what the region system is.
**Suggestion:** a rule for new work: region-specific code goes in files of our own
(`src/universe/` or one file per region), with only small calls ("hooks") in upstream files.
Move existing code over gradually, when touched.

---

## B. The import pipeline

### B1. Re-running the import needs four commands in the right order and a local checkout
`gen_johto_ids.py`, `import_gs.py`, `gs_sprites.py`, `gen_johto_trainers.py`, run by hand from
`~/personal/johto-source/`, which exists only on the first computer. The port's commit is
recorded in the generated headers but not checked: a newer checkout would silently import
different maps. (The imported files are committed, so building needs none of this; only
re-importing does.)
**Suggestion:** one script (`tools/universe/import_all.sh`) that checks out the pinned commit
and runs the steps in order, and a line in STATUS on how to get the source on the other
computer.

### B2. Where our edits to imported maps may live is only half written down
Script changes are patches (`gs_patches/`); map changes are lists in `import_gs.py`
(`CUT_WARPS`, `CUT_OBJECTS`); anything edited directly in `data/maps/<imported map>` is lost at
the next import. That is a good design, but it is not written down anywhere a newcomer would
look.
**Suggestion:** a short "editing imported maps" section in the region template (A1).

---

## C. The documents

### C1. Three authors' documents are mixed, with no index
`docs/` holds expansion's own manual (tutorials, changelogs, STYLEGUIDE, SUMMARY), the native
port's (ARCHITECTURE, RESEARCH, BUILDING, RUNNING, UPGRADING, C-RULES) and ours (STATUS, FIXES,
GAME_CHANGES, MUSIC_PLACEHOLDERS, and the later part of DECISIONS), side by side.
**Suggestion:** move ours into `docs/universe/` (or at least add an index at the top of
STATUS naming which documents are ours).

### C2. STATUS is a diary, not a status page
It is meant to tell the other computer "where we left off", but its heading still says "Right
now: Johto J2", its "Last updated" line is several batches old, and the current state is
spread over 148 lines of reverse-order entries.
**Suggestion:** STATUS becomes one screen: what is in, what is in progress, what is next, open
questions. The diary moves to a `JOURNAL.md` (or is left to the git history).

### C3. CLAUDE.md is out of date
It says expansion 1.17.1 (it is 1.17.2) and "Phase 0B (now)", and its phase list no longer
matches what we are doing. Every session starts from this file.
**Suggestion:** update it with the current phase plan once we agree on it (D1).

### C4. DECISIONS.md is 3,600 lines; FIXES.md is turning into a bug tracker
DECISIONS holds 107 entries, the port's and ours together. FIXES numbers have grown out of
order (13, 13b, 13d, 13c, 13e, 13f).
**Suggestion:** split DECISIONS into the port's (kept as they are) and ours; regroup FIXES by
region, renumbered. (GitHub Issues would also work, if you want them; `gh` is not installed in
WSL yet.)

---

## D. Process

### D1. Content has run ahead of the plan's foundations
CLAUDE.md's plan was: prove past 32 MB (Phase 0B) → controller, 640×480, ARM64 → one test
region → handheld → grow. We have added three regions, but:
- the Phase 0B size checks are still open (FIXES);
- the ARM64 build was last made on 2026-12-03, before most of Johto, and STATUS has no record of
  it passing under `qemu-aarch64` (rule H9);
- memory use and frame time with all regions in (H8: well under 512 MB) have not been measured.
Each new region makes a late surprise there more expensive.
**Suggestion:** before more content: build ARM64, run the replays under qemu, and measure
memory and frame time; then finish Phase 0B's checks.

### D2. Tests prove that maps load, not that the game works
22 replays and the merge set catch crashes and broken links well. Nothing plays a story event
past Johto's opening. Whether GitHub runs our CI (`.github/workflows/native.yml`) on every push
is unknown from here.
**Suggestion:** this is review phase 2's subject (play-through); for now, check the Actions
tab on GitHub.

### D3. Old branches
Nine local branches, seven of them merged.
**Suggestion:** delete the merged ones.

---

## Questions for the owner
1. A1: shall we write the region template and bring Gen 1 Kanto up to it before Sinnoh?
2. A2: is Gen 2 Kanto part of Johto or of Kanto? Prefix every imported map, or only clashes?
3. A3/A4: append-only map groups, and flags counted per region or a fixed budget?
4. C1-C4: OK to reorganize our documents (index, short STATUS, split DECISIONS, regrouped FIXES)?
5. D1: ARM64 and memory check before any more content?
