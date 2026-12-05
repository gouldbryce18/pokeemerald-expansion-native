# Plan: Emerald Legacy's features in Pokémon Universe (2026-12-04)

The owner's list (2026-12-04): features of Pokémon Emerald Legacy to build on our base, for every
region unless marked Hoenn-only. Legacy's code is not copied (its site and repository state no
license); we build the features ourselves from what its documentation says. Sources: the site
https://mryakobo.github.io/poke-emerald-legacy-docs and the spreadsheet it links (species,
moves, learnsets, abilities as tables), read 2026-12-04. Nothing below is built yet.

## Status of each feature

| Feature | Expansion today | Work |
|---|---|---|
| Running indoors | `OW_RUNNING_INDOORS` GEN_LATEST: **already on** | none |
| Nature-coloured stats on the Summary | `P_SUMMARY_SCREEN_NATURE_COLORS` TRUE: **already on** | none |
| IVs and EVs on the Summary (A cycles) | `P_SUMMARY_SCREEN_IV_EV_INFO` FALSE | a config switch |
| Bag sorting | expansion's bag has Sort (name, type, amount, number): **already on** | none |
| Bigger bag | pockets 30 items, 30 key items, 16 balls, 64 TM/HM, 46 berries | raise the sizes; SaveBlock1 has room (8 sectors, 4 used) |
| Items to the PC when the bag is full | no | code: a full bag sends the item to the item PC, with a message |
| Fast Save | no | code; see question 4 |
| Fast Heal (full text the first time) | no | code: the nurse's short version after the first heal |
| Fast Surf | no | code; see question 4 |
| Smashed rocks, cut trees stay cleared | no | Legacy: only Route 111's rocks and the Cut trees on Routes 103 and 116. Ours: a flag per such object, every region; see question 5 |
| Free move tutors reusable after the game | Emerald's tutors are one use | code: after the Hall of Fame (per region: its own champion), a tutor's "used" flag is ignored |
| Hail: Ice types Def x1.5, Blizzard never misses | Blizzard: **already** (`B_BLIZZARD_HAIL`); the Def boost is snow's only | code: hail gives it too |
| Sandstorm: Rock Sp. Def x1.5 | `B_SANDSTORM_SPDEF_BOOST`: **already on** | none (Legacy's Sandstorm text also names Steel and Ground: question 6) |
| Illuminate | `B_ILLUMINATE_EFFECT` Gen 9 = Legacy's (no accuracy drops, ignores evasion): **already** | its field effect (more encounters) is expansion's too |
| Magma Armor | freeze immunity | code: Water damage much reduced (Legacy: "8x resistance"); Magcargo only, Camerupt gets Flame Body |
| Stench | flinch chance | code: raises evasion in battle; fewer wild encounters (as now) |
| Sand Veil | evasion in sandstorm | code: also Sp. Def up and sandstorm-immune like a Rock type; fewer encounters in Route 111's desert |
| Pickup | expansion's table | Legacy's table by level (10 bands, 11 items each): data |
| Species ability changes | | the spreadsheet's species table against ours: to list |
| Move changes | | 131 changed moves: 9 already as Legacy, 122 to do; see question 1 |
| Learnset changes | | **not taken** (owner, 2026-12-04): expansion's learnsets stay |
| Trade evolutions without trading, not by level | the Linking Cord exists and 12 of 30 trade evolutions take it | Legacy itself uses levels for Haunter, Kadabra, Graveler, Machoke: we do not (owner). Linking Cord for the other 18 and/or a trade-back NPC: still undecided (owner) |
| Hoenn only: Steven Champion, Wallace Sootopolis leader, Juan after the game | | story and trainer data; Legacy's teams are in the spreadsheet's trainer table |

## The moves, compared with ours

Legacy's "before" values are Gen 3's; ours are expansion's newest. Of the 131 rows:
- 9 are already as Legacy in our game.
- Power, accuracy or PP raised above ours: 142 values (49 power, 43 accuracy, 50 PP).
- **Below ours, 26 values:** 18 where Legacy raised Gen 3's value less than later games did
  (Bubble: Gen 3 20, Legacy 30, ours 40), and 8 where Legacy lowered it on purpose (Sky Attack
  140 to 120, as it no longer charges).
- Type changes: Cut to Bug, Egg Bomb to Grass, Razor Wind to Flying, Spike Cannon to Steel.
- New effects: Cut (high crit), Hyper Voice (30% confusion), Razor Wind (traps 2-5 turns), Sky
  Attack (no charge; flinch or crit), Stockpile (Def and Sp. Def kept after use), Muddy Water
  (50% Speed drop), and the weather moves above. Waterfall's flinch, Leaf Blade's crit and
  Triple Kick's rising power are already expansion's.
- Not taken: "Ghost moves special, Dark physical" (excluded: expansion splits per move).

The full comparison is made by a script from the spreadsheet (to be added as
`tools/universe/legacy_moves.py`, so it can be checked again).

## Questions for the owner

Answered 2026-12-04: 1 (b) Legacy's numbers exactly; 2: neither, changed the same day: keep
expansion's learnsets as they are, no Legacy learnset changes; 4: Fast Save as proposed, no Fast Surf for now; 5: every breakable rock and
cut tree in every region. Open: 3 (trade evolutions) and 6 (sandstorm).


1. **Moves below ours** (26 values): (a) keep whichever is higher, ours or Legacy's, but take
   Legacy's 8 deliberate cuts (they pay for a buff); (b) Legacy's numbers exactly; (c) never
   lower anything.
2. **Learnsets**: (a) keep our modern learnsets and apply only what Legacy changed against
   Gen 3: a move Legacy gives earlier is learned at Legacy's level if that is earlier than ours,
   and a move Legacy adds is added; (b) use Legacy's learnsets as they are for the Gen 1-3
   Pokémon (Gen 3 movepools: no moves from later games).
3. **Trade evolutions**: Linking Cord, a trade-back NPC, or both (open since the list).
4. **Fast Save and Fast Surf**: Legacy's documentation only names them. Proposed: Fast Save
   skips the "already a saved game, overwrite?" question and the save's waits; Fast Surf moves at
   running speed on water (B held). Or something else?
5. **Rocks and trees**: only Legacy's three places, or every breakable rock and cut tree in
   every region (a flag each: about 250 flags)?
6. **Sandstorm's Sp. Def boost**: Rock types only (as modern games and Legacy's summary), or
   Steel and Ground too (Legacy's move text)?

## Order of work (each its own branch, tested and merged)

1. The switches and small things: IV/EV on the Summary; hail's Def boost; the bigger bag and
   items to the PC; Fast Heal; tutors after the game.
2. Moves, with the comparison script.
3. Abilities and species abilities, Pickup.
4. Trade evolutions (after question 3).
5. Fast Save, rocks and trees.
6. Hoenn's story: Steven, Wallace, Juan.

Not in this plan, as the owner listed them: the excluded features, and the undecided ones (early
fast travel, the medicine menu staying open, Match Call, stat buffs, earlier evolutions, species
earlier), and the unreviewed parts (rematches, TMs, berries, legendaries, gifts, the Frontier,
Trainer Hill).

## Learnsets that grow region by region (the owner's idea, 2026-12-04; not built yet)

Not an Emerald Legacy feature. Expansion has no switch for it: `P_LVL_UP_LEARNSETS` picks one
generation's learnsets when the game is built. Its data covers every generation, though:
`src/data/pokemon/level_up_learnsets/gen_1.h` to `gen_9.h`, 1104 learnsets each, every species
in every file (a later species has its first game's list in the older files).

Decided:
- Each region has a generation (Kanto 1, Johto 2, Hoenn 3, ... Paldea 9). A generation unlocks
  when the player starts that region, at its home (the mother's scene), with a universe flag
  per region (`include/constants/universe.h`).
- **Combined**: the player's Pokémon learn by level-up from every unlocked generation's list
  merged (each move once, at its earliest level). The Move Reminder offers the same.
- Only the player's Pokémon: trainers and wild Pokémon keep expansion's Gen 9 learnsets.
- The one lookup, `GetSpeciesLevelUpLearnset()` (`src/pokemon.c`), gains a player version that
  the player's level-ups, evolutions and Move Reminder call.

- Gifts and eggs start with moves from the unlocked generations, like the player's other
  Pokémon (the owner was unsure; this is the recommendation, easy to change).
- **TMs unlock by region**: a TM teaches a species only if the species could learn that move in
  a game of an unlocked generation (expansion's per-game data, `tools/learnset_helpers/
  porymoves_files/`, kept per generation instead of merged).
- Tutors stay as they are: each region's tutors are in that region only.
