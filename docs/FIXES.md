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

- **J5 (Route 35 to Ecruteak) and the Bug-Catching Contest**: every map loads and draws (`johto_j5j8_maps_*.replay`, 2026-12-04); the contest itself never run. Check a full contest:
  enter with 6 Pokémon, save during it, catch, retire, get judged, and the party comes back; and a
  white-out during it.

- **J6 (Routes 38-41, Olivine, Cianwood, Whirl Islands)**: every map loads and draws (2026-12-04); events never run. Worth trying: the
  Tentacool gift in Cianwood's Pokémon Center (`Common_EventScript_GiftMon`), Baoba's Gold/Silver
  choice on Route 39, the lighthouse, and the S.S. Aqua's menu.

- **J7 (Mahogany, Lake of Rage, the Rocket hideout)**: every map loads and draws (2026-12-04); events never run. Worth trying: the red
  Gyarados, the hideout with Lance (the first map imported under a new name), the Magikarp fisherman.

- **J8 (Route 44, Ice Path, Blackthorn, Dragon's Den, Route 45)**: every map loads and draws (2026-12-04); events never run.
- **J9 (Routes 26-27, Tohjo Falls, Victory Road, Indigo Plateau, the Pokémon League)**: every map
  loads and draws (`johto_j9_maps.replay`, 2026-12-04); the Elite Four, Lance, the Hall of Fame and
  Tohjo Falls' Celebi scene (our `CheckCelebi`) never run. The Hall of Fame is HG/SS's room with
  the port's scripts: whether it saves a Hall of Fame entry and what happens after (credits, back
  to New Bark) is untested. Worth trying:
  the Ice Path's sliding floors, the Dragon's Shrine quiz, and the double battle in Dragon's Den with
  Silver as partner (his team depends on `VAR_STARTER_MON`, which is Hoenn's/Kanto's starter: item 3).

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
- ~~**No Whirlpool**~~ Done 2026-12-04: HM09 Whirlpool (item 885), the field move
  (`FIELD_MOVE_WHIRLPOOL`, 7th badge), the whirlpools' script (`EventScript_Whirlpool`, ours in
  `gs_common.inc`) and the party-menu use (`src/fldeff_whirlpool.c`); Lance gives the HM again.
  Not tried in the game yet (tier 2). The badge is still Hoenn's 7th (item 3).
- **The S.S. Aqua's destinations need the owner's decision.** As the port wrote it, it goes to
  Vermilion (not imported: it brings you back) and, with their tickets, Emerald's Southern,
  Birth and Faraway Islands; after beating Red, also Slateport and the Battle Frontier, which is a
  way from Johto into Hoenn. Does that fit the one-journey plan (Kanto → Johto → Hoenn)?
- **The Magikarp fisherman** (Lake of Rage) wants a level 100 Magikarp, the port's rule; HG/SS
  judges the Magikarp's length.
11. **Nuzlocke mode**: the port's is not in our game (its checks are off). Owner to decide whether
    to have one at all.
- Johto's trainers can have mid-battle lines (`sJohtoTrainerSlides`); none are written yet.

- **Johto's Elite Four battle backgrounds are Hoenn's** (`include/constants/map_types.h`): Will
  fights on Phoebe's, Koga and Karen on Sidney's, Bruno and Lance on the plain one. The port drew
  its own; they would need copying in (graphics and the battle-background table).

## 4. Comes with maps not imported yet

12. **The Route 34 Day-Care's Eevee does nothing**: its script is Ecruteak City's
    (`EcruteakCity_EventScript_Eevee`). Comes with Ecruteak.
13. **Exits to maps not imported yet** lead back to themselves (warps) or are left out
    (connections). Now (after J9): Ecruteak → Tin Tower and the Bell Tower path (Bellchime Trail,
    also from the second sage office); Route 40 → the Battle Frontier gate (Trainer Hill); Cianwood
    → Cliff Edge Gate (Route 47); Route 26 North and the reception gate → Route 28; New Bark's
    two doors to the port's "world hub" and Tin Tower's roof (the port's own shortcuts, not HG/SS).
    The importer lists them each run.
14. **The Magnet Train goes nowhere**: Goldenrod's station warps back to itself. Saffron's station
    comes with HnS's HGSS Kanto.

13b. **Links from Johto into our other regions are cut (owner to decide; found 2026-12-04).** The
    port joins Johto to its own Kanto: Route 26 North's east edge and the reception gate's door go
    to Route 22, and Ecruteak's Battle Frontier door to the Battle Tower lobby. Our game has those
    ids too, as FRLG's Route 22 and Hoenn's Battle Frontier, and the importer kept the links until
    J9; now it keeps only links between Johto's own maps. Kept, they would have joined two regions
    one way (FRLG's Route 22 does not link back, and its map is not the port's). How Johto meets
    Kanto (and whether Johto gets its own Battle Frontier) is a region-transition design question.
13c. **Two Indigo Plateaus, two Victory Roads, two Routes 23.** J9 brings HG/SS's (Johto's League,
    reached from Route 26/27) beside FRLG Kanto's own; the clashing ones came in as
    `MAP_GS_ROUTE23`, `MAP_GS_POKEMON_LEAGUE_BRUNOS_ROOM`, `..._CHAMPIONS_ROOM`, `..._HALL_OF_FAME`,
    with `MAPSEC_GS_INDIGO_PLATEAU`, `MAPSEC_GS_VICTORY_ROAD` and `HEAL_LOCATION_GS_INDIGO_PLATEAU`.
    Whether the finished game keeps both Leagues (one per generation's story) or merges them is the
    owner's call.

## 5. Big separate jobs

15. **Music is stand-ins**: every one is in `docs/MUSIC_PLACEHOLDERS.md` (41 map/scene songs,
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
