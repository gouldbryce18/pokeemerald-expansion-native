# Music placeholders

Johto's music is not imported yet: it needs HeartGold/SoulSilver's songs and instrument
samples. Until then every Johto song plays a **stand-in** of ours (Emerald's, or FireRed's
where it fits better). This file lists every stand-in so each can be replaced.

**Keep it up to date:** whoever adds a stand-in adds its row here, in the same commit.
**To replace one:** import the real song, then change its line in the file named in each
section (one line per song; the maps and scripts use the HG name and need no change).
Fill in the last column when a song is replaced, and keep the row.

## 1. Map and scene music: `include/constants/songs_gs.h`

Each `MUS_HG_*` name is a `#define` to the stand-in. "In a scene": a script plays it
(a rival appearing, someone leading the player, ...), not the map itself.

| HG/SS song | Plays now (stand-in) | Where it is heard | Replaced (date, song) |
|---|---|---|---|
| `MUS_HG_NEW_BARK` | `MUS_LITTLEROOT` | NewBarkTown, NewBarkTown_House1, NewBarkTown_House2, NewBarkTown_PlayersHouse_1F, NewBarkTown_PlayersHouse_2F | |
| `MUS_HG_ROUTE29` | `MUS_ROUTE101` | Gate_Route29_Route46, Route29 | |
| `MUS_HG_CHERRYGROVE` | `MUS_OLDALE` | CherrygroveCity, CherrygroveCity_House1, CherrygroveCity_House2, CherrygroveCity_House3 | |
| `MUS_HG_ELM_LAB` | `MUS_BIRCH_LAB` | NewBarkTown_Lab | |
| `MUS_HG_POKE_CENTER` | `MUS_POKE_CENTER` | AzaleaTown_PokemonCenter, CherrygroveCity_PokemonCenter, GoldenrodCity_PokemonCenter, Route32_PokemonCenter, VioletCity_PokemonCenter | |
| `MUS_HG_POKE_MART` | `MUS_POKE_MART` | AzaleaTown_Mart, CherrygroveCity_Mart, GoldenrodCity_BikeShop, GoldenrodCity_DepartmentStoreBasement, GoldenrodCity_DepartmentStore_1F, GoldenrodCity_DepartmentStore_2F, GoldenrodCity_DepartmentStore_3F, GoldenrodCity_DepartmentStore_4F, GoldenrodCity_DepartmentStore_5F, GoldenrodCity_DepartmentStore_6F, VioletCity_Mart | |
| `MUS_HG_ENCOUNTER_RIVAL` | `MUS_RG_ENCOUNTER_RIVAL` | AzaleaTown (in a scene), CherrygroveCity (in a scene), GoldenrodCity_UndergroundSwitches (in a scene), SproutTower_3F (in a scene) | |
| `MUS_HG_FOLLOW_ME_1` | `MUS_FOLLOW_ME` | CherrygroveCity (in a scene), VioletCity (in a scene) | |
| `MUS_HG_RIVAL_EXIT` | `MUS_RG_RIVAL_EXIT` | AzaleaTown (in a scene), CherrygroveCity (in a scene), GoldenrodCity_UndergroundSwitches (in a scene) | |
| `MUS_HG_ROUTE30` | `MUS_ROUTE104` | Gate_Route31_VioletCity, Gate_RuinsOfAlph_Route32, Route30, Route30_House, Route30_MrPokemonsHouse, Route31, Route32, Route33 | |
| `MUS_HG_VIOLET` | `MUS_RUSTBORO` | VioletCity, VioletCity_House1, VioletCity_House2, VioletCity_TrainerSchool | |
| `MUS_HG_SPROUT_TOWER` | `MUS_MT_PYRE` | SproutTower_1F, SproutTower_2F, SproutTower_3F | |
| `MUS_HG_OAK` | `MUS_RG_OAK` | Route30_MrPokemonsHouse (in a scene) | |
| `MUS_HG_KIMONO_GIRL` | `MUS_ENCOUNTER_FEMALE` | GoldenrodCity_UndergroundTunnel (in a scene), IlexForest (in a scene), VioletCity (in a scene) | |
| `MUS_HG_GYM` | `MUS_GYM` | AzaleaTown_Gym, GoldenrodCity_Gym, VioletCity_Gym | |
| `MUS_HG_ROUTE42` | `MUS_ROUTE113` | Route46 | |
| `MUS_HG_ROUTE34` | `MUS_ROUTE110` | Gate_IlexForest_Route34, Gate_RuinsOfAlph_Route36, Route34, Route34_DayCare | |
| `MUS_HG_RUINS_OF_ALPH` | `MUS_SEALED_CHAMBER` | RuinsOfAlph_B1F, RuinsOfAlph_Lab, RuinsOfAlph_Outside, RuinsOfAlph_PuzzleAndRewardChambers, RuinsOfAlph_WordsRoom1, RuinsOfAlph_WordsRoom2, RuinsOfAlph_WordsRoom3, RuinsOfAlph_WordsRoom4 | |
| `MUS_HG_UNION_CAVE` | `MUS_RG_MT_MOON` | DarkCave_NorthSide, DarkCave_SouthSide, IlexForest, SlowpokeWell_B1F, SlowpokeWell_B2F, UnionCave_1F, UnionCave_B1F, UnionCave_B2F | |
| `MUS_HG_GOLDENROD` | `MUS_LILYCOVE` | GoldenrodCity, GoldenrodCity_BillsHouse, GoldenrodCity_DepartmentStoreElevator, GoldenrodCity_DepartmentStore_7F, GoldenrodCity_DepartmentStore_7FNight, GoldenrodCity_FlowerShop, GoldenrodCity_House1, GoldenrodCity_House2, GoldenrodCity_House3, GoldenrodCity_RadioTower_1F, GoldenrodCity_RadioTower_2F, GoldenrodCity_RadioTower_3F, GoldenrodCity_RadioTower_4F, GoldenrodCity_RadioTower_5F, GoldenrodCity_RadioTower_5F (in a scene), GoldenrodCity_TrainStation, GoldenrodCity_UndergroundEntrance, GoldenrodCity_UndergroundTunnel | |
| `MUS_HG_ROCKET_TAKEOVER` | `MUS_RG_ROCKET_HIDEOUT` | GoldenrodCity (in a scene), GoldenrodCity_UndergroundStorage, GoldenrodCity_UndergroundSwitches | |
| `MUS_HG_AZALEA` | `MUS_FALLARBOR` | AzaleaTown, AzaleaTown_House1, AzaleaTown_KurtsHouse, Gate_AzaleaTown_IlexForest | |
| `MUS_HG_GAME_CORNER` | `MUS_GAME_CORNER` | GoldenrodCity_GameCorner | |
| `MUS_HG_ECRUTEAK` | `MUS_FORTREE` | EcruteakCity, its houses, sage offices, Mart's and the Gate_EcruteakCity_* gates | |
| `MUS_HG_ROUTE38` | `MUS_ROUTE120` | Route36, Route37 | |
| `MUS_HG_NATIONAL_PARK` | `MUS_VERDANTURF` | NationalPark_Normal, NationalPark_BugContest | |
| `MUS_HG_BURNED_TOWER` | `MUS_RG_POKE_TOWER` | BurnedTower_1F, BurnedTower_B1F | |
| `MUS_HG_DANCE_THEATER` | `MUS_CONTEST_LOBBY` | EcruteakCity_Theater | |
| `MUS_HG_CIANWOOD` | `MUS_DEWFORD` | CianwoodCity and its buildings | |
| `MUS_HG_LIGHTHOUSE` | `MUS_ABANDONED_SHIP` | OlivineCity_Lighthouse | |
| `MUS_HG_POKEGEAR_REGISTERED` | `MUS_REGISTER_MATCH_CALL` | Route39 (in a scene: Baoba registers his number) | |
| `MUS_HG_EUSINE` | `MUS_ENCOUNTER_MALE` | CianwoodCity (in a scene) | |
| `MUS_HG_KIMONO_GIRL_DANCE` | `MUS_SOOTOPOLIS` | WhirlIslands_LugiaChamber (in a scene) | |
| `MUS_HG_VS_LUGIA` | `MUS_RG_VS_LEGEND` | WhirlIslands_LugiaChamber (in a scene) | |
| `MUS_HG_ICE_PATH` | `MUS_RG_SEVII_CAVE` | IcePath_1F, B1F-B4F | |
| `MUS_HG_DRAGONS_DEN` | `MUS_RG_SEVII_DUNGEON` | DragonsDen_Entrance, DragonsDen_Cavern, DragonsDen_Shrine | |
| `MUS_HG_TEAM_ROCKET_HQ` | `MUS_RG_ROCKET_HIDEOUT` | MahoganyTown_Shop (in a scene), RocketHideout_B1F-B3F | |
| `MUS_HG_ROUTE26` | `MUS_RG_ROUTE11` | Route26, Route26North, Route27, their houses | |
| `MUS_HG_VICTORY_ROAD` | `MUS_RG_VICTORY_ROAD` | VictoryRoadKanto_1F, B1F, B2F | FRLG's own Victory Road song |
| `MUS_HG_POKEMON_LEAGUE` | `MUS_RG_VICTORY_ROAD` | IndigoPlateau, the Pokémon League rooms | FRLG's Indigo Plateau plays it too |
| `MUS_HG_RADIO_ROCKET` | `MUS_RG_ROCKET_HIDEOUT` | TohjoFalls_GiovanniRoom (in a scene) | |
| `MUS_HG_BELL_TOWER` | `MUS_MT_PYRE` | BellchimeTrail, TinTower_1F-9F | |
| `MUS_HG_VS_HO_OH` | `MUS_RG_VS_LEGEND` | TinTower_RoofDay, TinTower_RoofNight (in a scene) | |
| `MUS_HG_ROUTE47` | `MUS_ROUTE119` | Route47, Route48, CliffEdgeGate, CliffEdgeCave, EmbeddedTower | |
| `MUS_HG_SAFARI_ZONE` | `MUS_SAFARI_ZONE` | the Safari Zone's six areas | Emerald's Safari Zone song |
| `MUS_HG_SAFARI_ZONE_GATE` | `MUS_RG_FUCHSIA` | SafariZoneGate, its entrance building | |
| `MUS_HG_PALLET` | `MUS_RG_PALLET` | Gen 2 Pallet Town and its buildings | FRLG's own Pallet song |
| `MUS_HG_ROUTE1` | `MUS_RG_ROUTE1` | Gen 2 Route 1 | |
| `MUS_HG_ROUTE3` | `MUS_RG_ROUTE3` | Gen 2 Route 22 (HG/SS plays Route 3's song there) | |
| `MUS_HG_VIRIDIAN_FOREST` | `MUS_RG_VIRIDIAN_FOREST` | Gen 2 Viridian Forest | |
| `MUS_HG_PEWTER` | `MUS_RG_PEWTER` | Gen 2 Pewter City | |
| `MUS_HG_MT_MOON_SQUARE` | `MUS_RG_MT_MOON` | Gen 2 Mt. Moon outside, its shop | |
| `MUS_HG_CERULEAN` | `MUS_RG_FUCHSIA` | Gen 2 Cerulean City | FRLG's Cerulean plays it too |
| `MUS_HG_ROUTE24` | `MUS_RG_ROUTE24` | Gen 2 Routes 24-25 | |
| `MUS_HG_ROCK_TUNNEL` | `MUS_RG_MT_MOON` | Gen 2 Rock Tunnel | FRLG's Rock Tunnel plays it too |
| `MUS_HG_LAVENDER` | `MUS_RG_LAVENDER` | Gen 2 Lavender Town | |
| `MUS_HG_VERMILION` | `MUS_RG_VERMILLION` | Gen 2 Vermilion City | |
| `MUS_HG_CINNABAR` | `MUS_RG_CINNABAR` | Gen 2 Cinnabar Island | |
| `MUS_HG_CELADON` | `MUS_RG_CELADON` | Gen 2 Celadon City | |
| `MUS_HG_ROUTE11` | `MUS_RG_ROUTE11` | Gen 2 Routes 11, 12, 16 | |
| `MUS_HG_SS_AQUA` | `MUS_RG_SS_ANNE` | the S.S. Aqua | FRLG's ship |
| `MUS_HG_RADIO_POKE_FLUTE` | `MUS_RG_POKE_FLUTE` | Route 11/12's Snorlax (in a scene) | |

Not stand-ins yet but will be: HG/SS's Bug-Catching Contest songs (the preparation tune and the
1st/2nd/3rd place fanfares); the contest scripts play Emerald's item and badge fanfares.

Note: the port gives Ilex Forest and Slowpoke Well the Union Cave song; HG/SS has their own
(check when replacing).

## 2. Trainer encounter music: `tools/universe/gen_johto_trainers.py` (`ALIASES`)

The tune when a Johto trainer spots the player. Each HG/SS encounter tune maps to one of
ours; change the alias (and run the tool) once the real one is imported.

| HG/SS encounter tune | Plays now (ours) | Replaced (date, song) |
|---|---|---|
| `TRAINER_ENCOUNTER_MUSIC_HG_CHAMPION` | `TRAINER_ENCOUNTER_MUSIC_ELITE_FOUR` | |
| `TRAINER_ENCOUNTER_MUSIC_HG_BOY_1` | `TRAINER_ENCOUNTER_MUSIC_MALE` | |
| `TRAINER_ENCOUNTER_MUSIC_HG_BOY_2` | `TRAINER_ENCOUNTER_MUSIC_COOL` | |
| `TRAINER_ENCOUNTER_MUSIC_HG_GIRL_1` | `TRAINER_ENCOUNTER_MUSIC_GIRL` | |
| `TRAINER_ENCOUNTER_MUSIC_HG_GIRL_2` | `TRAINER_ENCOUNTER_MUSIC_FEMALE` | |
| `TRAINER_ENCOUNTER_MUSIC_HG_SUSPICIOUS_1` | `TRAINER_ENCOUNTER_MUSIC_SUSPICIOUS` | |
| `TRAINER_ENCOUNTER_MUSIC_HG_SUSPICIOUS_2` | `TRAINER_ENCOUNTER_MUSIC_SUSPICIOUS` | |
| `TRAINER_ENCOUNTER_MUSIC_HG_SAGE` | `TRAINER_ENCOUNTER_MUSIC_INTENSE` | |
| `TRAINER_ENCOUNTER_MUSIC_SILVER` | `TRAINER_ENCOUNTER_MUSIC_INTENSE` | |
| `TRAINER_ENCOUNTER_MUSIC_ROCKET` | `TRAINER_ENCOUNTER_MUSIC_DANGEROUS` | |

## 3. Battle music (no table yet)

Johto's wild and trainer battles, Gym Leader and rival battles, and the victory tunes all
play Emerald's (expansion chooses them by trainer class and battle type, `GetBattleBGM`).
HG/SS's Johto battle themes need a region check there when they are imported.

## Not placeholders

FireRed's Kanto plays FireRed's own music; Hoenn plays Emerald's. Neither is listed here.
