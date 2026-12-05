#ifndef GUARD_CONSTANTS_VARS_JOHTO_H
#define GUARD_CONSTANTS_VARS_JOHTO_H

// Made by tools/universe/gen_johto_ids.py; Johto is frozen since 2026-12-04 (docs/UNIVERSE_DECISIONS.md): edit by hand.
// The Gen 2 port's own vars, in a Johto block kept in Johto's save space.
// From smithk200/Gold-And-Silver-Gen-3-Decomp 86e3c73dcf5d85f5f475c63ccd869dcdff26874f.

#define JOHTO_VARS_START 0x4100 // REGION_VARS_START: the same numbers in every region
#define JOHTO_VARS_END   0x41ff
#define JOHTO_VARS_COUNT (JOHTO_VARS_END - JOHTO_VARS_START + 1)

#define VAR_REPEL_LAST_USED                                      0x414e // port 0x404e
#define VAR_NEWBARK_TOWN_STATE                                   0x4150 // port 0x4050
#define VAR_STARTER_SPECIES                                      0x4151 // port 0x4051
#define VAR_NEWBARKTOWN_LABSTATE                                 0x4152 // port 0x4052
#define VAR_CHERRYGROVE_CITY_STATE                               0x4153 // port 0x4053
#define VAR_PALLETTOWN_LABSTATE                                  0x4154 // port 0x4054
#define VAR_COMPLETED_LUGIA                                      0x4155 // port 0x4055
#define VAR_COMPLETED_HO_OH                                      0x4156 // port 0x4056
#define VAR_VIOLET_CITY_STATE                                    0x4157 // port 0x4057
#define VAR_AZALEA_TOWN_STATE                                    0x4158 // port 0x4058
#define VAR_GOLDENROD_CITY_STATE                                 0x4159 // port 0x4059
#define VAR_ECRUTEAK_CITY_STATE                                  0x415a // port 0x405a
#define VAR_MAHOGANY_TOWN_STATE                                  0x415b // port 0x405b
#define VAR_OLIVINE_CITY_STATE                                   0x415c // port 0x405c
#define VAR_CIANWOOD_CITY_STATE                                  0x415d // port 0x405d
#define VAR_SAFARI_ZONE_GATE_STATE                               0x415e // port 0x405e
#define VAR_BLACKTHORN_CITY_STATE                                0x415f // port 0x405f
#define VAR_PALLET_TOWN_STATE                                    0x4160 // port 0x4060
#define VAR_VIRIDIAN_CITY_STATE                                  0x4161 // port 0x4061
#define VAR_PEWTER_CITY_STATE                                    0x4162 // port 0x4062
#define VAR_CERULEAN_CITY_STATE                                  0x4163 // port 0x4063
#define VAR_VERMILION_CITY_STATE                                 0x4164 // port 0x4064
#define VAR_LAVENDER_TOWN_STATE                                  0x4165 // port 0x4065
#define VAR_CELADON_CITY_STATE                                   0x4166 // port 0x4066
#define VAR_SAFFRON_CITY_STATE                                   0x4167 // port 0x4067
#define VAR_FUCHSIA_CITY_STATE                                   0x4168 // port 0x4068
#define VAR_SPROUT_TOWER                                         0x4169 // port 0x4069
#define VAR_VIOLET_CITY_KIMONO_GIRL                              0x416a // port 0x406a
#define VAR_SLOWPOKE_TAIL                                        0x416b // port 0x406b
#define VAR_ILEX_FOREST_FARFETCHD                                0x416c // port 0x406c
#define VAR_ELEVATOR                                             0x416d // port 0x406d
#define VAR_TRAIN                                                0x416e // port 0x406e
#define VAR_LUGIA_OR_HOOH                                        0x416f // port 0x406f
#define VAR_KENYA                                                0x4170 // port 0x4070
#define VAR_BUG_CONTEST_STATE                                    0x4171 // port 0x4071
#define VAR_ECRUTEAK_CITY_THEATER                                0x4172 // port 0x4072
#define VAR_ROUTE39_BARN                                         0x4173 // port 0x4073
#define VAR_RUINSOFALPH_STATE                                    0x4174 // port 0x4074
#define VAR_SHUCKIE                                              0x4175 // port 0x4075
#define VAR_GETFLY                                               0x4176 // port 0x4076
#define VAR_ROCKET_HIDEOUT_STATUE_1                              0x4177 // port 0x4077
#define VAR_ROCKET_HIDEOUT_STATUE_2                              0x4178 // port 0x4078
#define VAR_ROCKET_HIDEOUT_STATUE_3                              0x4179 // port 0x4079
#define VAR_ROCKET_HIDEOUT_STATUE_4                              0x417a // port 0x407a
#define VAR_ROCKET_HIDEOUT_STATUE_5                              0x417b // port 0x407b
#define VAR_ROCKET_PASSWORD                                      0x417c // port 0x407c
#define VAR_ELECTRODES_FAINTED                                   0x417d // port 0x407d
#define VAR_LAKE_OF_RAGE_FISHERMAN                               0x417e // port 0x407e
#define VAR_BLACKTHORN_GYM_STATE                                 0x417f // port 0x407f
#define VAR_DRAGONS_DEN_QUIZ                                     0x4180 // port 0x4080
#define VAR_ROUTE27_STATE                                        0x4181 // port 0x4081
#define VAR_LEAGUE_STATE                                         0x4182 // port 0x4082
#define VAR_TIME_BASED_ENCOUNTER                                 0x4183 // port 0x4083
#define VAR_ICE_PATH_STATE                                       0x4184 // port 0x4084
#define VAR_SSAQUA_STATE                                         0x4185 // port 0x4085
#define VAR_CLEFAIRY_DOLL_STATE                                  0x4186 // port 0x4086
#define VAR_FAN_CLUB_GUY                                         0x418b // port 0x408b
#define VAR_FAN_CLUB_CLEFAIRY                                    0x418c // port 0x408c
#define VAR_KANTO_ROCKET_STORY_STATE                             0x418d // port 0x408d
#define VAR_SUICUNE_ENCOUNTERS                                   0x418e // port 0x408e
#define VAR_BILLS_GRANDPA                                        0x418f // port 0x408f
#define VAR_NUM_BADGES                                           0x4190 // port 0x4090
#define VAR_KANTO_SAFARI_ZONE_PROGRESS                           0x4191 // port 0x4091
#define VAR_BAOBA_QUEST_STATE                                    0x4192 // port 0x4092
#define VAR_CINNABAR_ISLAND_STATE                                0x4193 // port 0x4093
#define VAR_MT_SILVER_STATE                                      0x4194 // port 0x4094
#define VAR_EMBEDDED_TOWER                                       0x4196 // port 0x4096
#define VAR_TOHJO_FALLS_GIOVANNI_STATE                           0x4198 // port 0x4098
#define VAR_ROUTE22_GIOVANNI_STATE                               0x419a // port 0x409a
#define VAR_ROUTE27_BAOBA_CALL                                   0x419b // port 0x409b
#define VAR_NUZLOCKE_ENCOUNTERS_1                                0x41b8 // port 0x40b8
#define VAR_NUZLOCKE_ENCOUNTERS_2                                0x41b9 // port 0x40b9
#define VAR_NUZLOCKE_ENCOUNTERS_3                                0x41ba // port 0x40ba
#define VAR_NUZLOCKE_ENCOUNTERS_4                                0x41bb // port 0x40bb
#define VAR_NUZLOCKE_CATCHES_1                                   0x41bc // port 0x40bc
#define VAR_NUZLOCKE_CATCHES_2                                   0x41bd // port 0x40bd
#define VAR_NUZLOCKE_CATCHES_3                                   0x41be // port 0x40be
#define VAR_NUZLOCKE_CATCHES_4                                   0x41bf // port 0x40bf
#define VAR_ROUTE_NUMBER                                         0x41db // port 0x40db
#define VAR_SILVER_POSTGAME_STATE                                0x41e4 // port 0x40e4
#define VAR_DEBUG_OPTIONS                                        0x41e5 // port 0x40e5
#define VAR_SUICUNE_EVENT                                        0x41f7 // port 0x40f7
#define VAR_ENTEI_EVENT                                          0x41f8 // port 0x40f8
#define VAR_RAIKOU_EVENT                                         0x41f9 // port 0x40f9
#define VAR_SURF_MON_SLOT                                        0x41fd // port 0x40fd
#define VAR_FREEZE_SURF_BLOB                                     0x41fe // port 0x40fe
#define VAR_GARBAGEVAR                                           0x41ff // port 0x40ff

#endif // GUARD_CONSTANTS_VARS_JOHTO_H
