# Fixes and loose ends: the one list

Everything known to be broken, missing, guessed or untested, in the order to work on it
(Claude's proposed order, kept by the owner, 2026-12-04). **This is the only list**: add new items here, in the
right tier, and strike them through (with date and commit) when done. `STATUS.md` points here.
Music stand-ins have their own detailed list, `docs/MUSIC_PLACEHOLDERS.md` (item 15).

## 1. Fix soon: breaks saves or blocks play

1. **Johto's Day-Care shares Hoenn's data.** The Route 34 Day-Care uses `gSaveBlock1Ptr->daycare`,
   Route 117's: a Pokémon left in one is in the other. Johto needs its own Day-Care in `gJohtoSave`.
   Fix before real saves exist; it changes the save layout.
2. **Goldenrod Game Corner has no coin seller.** The clerk's script
   (`GoldenrodCity_GameCorner_EventScript_CoinsClerk`) was never written in the port, so the clerk
   does nothing; coins can't be bought and the prize Pokémon are out of reach.
3. **Badges, the starter and "got a Pokémon" are shared between regions** (Kanto M3):
   `VAR_STARTER_MON`, `FLAG_SYS_POKEMON_GET` and the badge flags are Hoenn's in every region.
   Needs the owner's badge rule first (how badges and gyms work across regions).
4. **A Route 34 door does nothing**: the port pointed it at Kanto's `Route7_EventScript_Door`.
   Small; can go with item 2.

## 2. Check soon: built but never tried in the game

5. **A Ruins of Alph puzzle solved to the end.** Only opening one, moving and rotating pieces was
   tried: the wall opening and the reward are unconfirmed.
6. **The gift and egg scripts**: `givenamedmon` (Bill's Eevee now; Kenya, Shuckie, Dratini, Voltorb
   later) and `giveoddegg` (the Day-Care's Odd Egg). Only "it builds and the map loads" is confirmed.
7. **The story through J2a-J4**: Elm's errand through Whitney (trainers, Gyms, Team Rocket in
   Slowpoke Well and Goldenrod). The story replay is shelved; the biggest unknown.

- **J5 (Route 35 to Ecruteak) and the Bug-Catching Contest**: built, never run. Check a full contest:
  enter with 6 Pokémon, save during it, catch, retire, get judged, and the party comes back; and a
  white-out during it.

- **J6 (Routes 38-41, Olivine, Cianwood, Whirl Islands)**: built, never run. Worth trying: the
  Tentacool gift in Cianwood's Pokémon Center (`Common_EventScript_GiftMon`), Baoba's Gold/Silver
  choice on Route 39, the lighthouse, and the S.S. Aqua's menu.

- **J7 (Mahogany, Lake of Rage, the Rocket hideout)**: built, never run. Worth trying: the red
  Gyarados, the hideout with Lance (the first map imported under a new name), the Magikarp fisherman.

## 3. Accuracy and polish (check against Heart & Soul)

8. **Tileset animations are off** for every Johto tileset (water, flowers, Ilex Forest, Slowpoke
   Well do not move); the port's animation code is not imported.
9. **Wild Pokémon use the all-day tables only**; the morning/day/night ones wait for
   `OW_TIME_OF_DAY_ENCOUNTERS`.
10. **Our values where the port's were missing or broken:**
    - Haircut friendship (Goldenrod Underground): +3 (older brother), +5 (younger) are guesses.
    - Department Store elevator: the port's "Floor 0" button shows as "B1F".
    - Odd Egg: 14% shiny for everyone; the port's testers'-names list that forced a shiny is left out.
    - Kenya (Route 31 errand) is given only with room in the party (her errand needs her carried);
      the other gift Pokémon go to the PC when the party is full (the port had no PC case).
    - Sprout Tower's pillar sway: the pace (about 1.3 s a sway) is ours.
- **The Bug-Catching Contest is the port's simpler version**: no time limit (HG/SS: 20 minutes;
  it ends when you talk to the attendant), Safari Balls (HG/SS: 20 Sport Balls), judged on max HP
  alone (HG/SS scores level, IVs, HP and species), the same three rival results every time, any day
  (HG/SS: Tuesday, Thursday, Saturday), and you may not swap a new catch for the one you hold.
- **No Whirlpool**: the field move Whirlpool and its HM don't exist in our game (Emerald's 8 HMs
  have no Whirlpool), so Lance, in the Rocket hideout, says he gives HM Whirlpool but gives nothing
  (a patch). The port has it all: Whirlpool as a 9th HM (`ITEM_HM09`, in `FOREACH_HM` between
  Waterfall and Dive) and `EventScript_Whirlpool` in its `data/scripts/field_move_scripts.inc`
  (bump into a whirlpool: with badge 7 and a Pokémon that knows Whirlpool, you slide 3 tiles past
  it). Our importer reported that script "defined nowhere" because it doesn't search that file, so
  the whirlpools on Route 41 (30), in Lugia's chamber (2) and, in J8, Dragon's Den (12) are plain
  obstacles. To add: the HM item, the HM list entry (and the learnsets regenerated), the script, and
  the importer reading field_move_scripts.inc. The badge check uses `FLAG_BADGE07_GET`, Hoenn's
  (item 3).
- **The S.S. Aqua's destinations need the owner's decision.** As the port wrote it, it goes to
  Vermilion (not imported: it brings you back) and, with their tickets, Emerald's Southern,
  Birth and Faraway Islands; after beating Red, also Slateport and the Battle Frontier, which is a
  way from Johto into Hoenn. Does that fit the one-journey plan (Kanto → Johto → Hoenn)?
- **The Magikarp fisherman** (Lake of Rage) wants a level 100 Magikarp, the port's rule; HG/SS
  judges the Magikarp's length.
11. **Nuzlocke mode**: the port's is not in our game (its checks are off). Owner to decide whether
    to have one at all.
- Johto's trainers can have mid-battle lines (`sJohtoTrainerSlides`); none are written yet.

## 4. Comes with maps not imported yet

12. **The Route 34 Day-Care's Eevee does nothing**: its script is Ecruteak City's
    (`EcruteakCity_EventScript_Eevee`). Comes with Ecruteak.
13. **Exits to maps not imported yet** lead back to themselves (warps) or are left out
    (connections). Now: New Bark → Route 27; Violet and the Ruins of Alph (and its gate) →
    Route 36; Goldenrod → Route 35 (north edge and both gate doors); Route 46 and Dark Cave's north
    side → Route 45; Ecruteak → Route 38, Route 42, Tin Tower and the Bell Tower path (Bellchime
    Trail, also from the second sage office); Route 40 → the Battle Frontier gate (Trainer Hill);
    Cianwood → Cliff Edge Gate (Route 47); Mahogany → Route 44. The importer lists them each run.
14. **The Magnet Train goes nowhere**: Goldenrod's station warps back to itself. Saffron's station
    comes with HnS's HGSS Kanto.

## 5. Big separate jobs

15. **Music is stand-ins**: every one is in `docs/MUSIC_PLACEHOLDERS.md` (23 map/scene songs,
    10 trainer encounter tunes, the battle music). Needs HG/SS's songs and about 760 instrument
    samples; smithk200's HQ-Mixer is GPLv3 and must not be taken.
16. **Kanto M4**: Kanto's own player sprite, trainers (FRLG Kanto's still share Emerald's table),
    wild Pokémon, music and region map by region (the `IS_FRLG` choices).
    **Kanto M5**: a real way into and out of Kanto (Mom's truck is a test; the owner wants it only
    at Kanto's end eventually).
17. **The start room**: no way back in; not yet redrawn in Porymap.
18. **Phase 0B size checks S2-S6** (only S1 is done). Less urgent: the game is far past 32 MB and runs.

## Trivial (do when touching the file)

- `data/maps/NewBarkTown/scripts.inc` has no newline at its end (a harmless assembler warning).
