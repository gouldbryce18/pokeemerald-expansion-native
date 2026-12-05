#ifndef GUARD_CONSTANTS_VARS_JOHTO_H
#define GUARD_CONSTANTS_VARS_JOHTO_H

// Made by tools/universe/gen_johto_ids.py; Johto is frozen since 2026-12-04 (docs/UNIVERSE_DECISIONS.md): edit by hand.
// The Gen 2 port's own vars, in a Johto block kept in Johto's save space.
// From smithk200/Gold-And-Silver-Gen-3-Decomp 86e3c73dcf5d85f5f475c63ccd869dcdff26874f.

#define JOHTO_VARS_START 0x4200 // REGION_VARS_START(REGION_JOHTO)
#define JOHTO_VARS_END   0x42ff
#define JOHTO_VARS_COUNT (JOHTO_VARS_END - JOHTO_VARS_START + 1)

#define VAR_REPEL_LAST_USED                                      0x424e // port 0x404e
#define VAR_NEWBARK_TOWN_STATE                                   0x4250 // port 0x4050
#define VAR_STARTER_SPECIES                                      0x4251 // port 0x4051
#define VAR_NEWBARKTOWN_LABSTATE                                 0x4252 // port 0x4052
#define VAR_CHERRYGROVE_CITY_STATE                               0x4253 // port 0x4053
#define VAR_PALLETTOWN_LABSTATE                                  0x4254 // port 0x4054
#define VAR_COMPLETED_LUGIA                                      0x4255 // port 0x4055
#define VAR_COMPLETED_HO_OH                                      0x4256 // port 0x4056
#define VAR_VIOLET_CITY_STATE                                    0x4257 // port 0x4057
#define VAR_AZALEA_TOWN_STATE                                    0x4258 // port 0x4058
#define VAR_GOLDENROD_CITY_STATE                                 0x4259 // port 0x4059
#define VAR_ECRUTEAK_CITY_STATE                                  0x425a // port 0x405a
#define VAR_MAHOGANY_TOWN_STATE                                  0x425b // port 0x405b
#define VAR_OLIVINE_CITY_STATE                                   0x425c // port 0x405c
#define VAR_CIANWOOD_CITY_STATE                                  0x425d // port 0x405d
#define VAR_SAFARI_ZONE_GATE_STATE                               0x425e // port 0x405e
#define VAR_BLACKTHORN_CITY_STATE                                0x425f // port 0x405f
#define VAR_PALLET_TOWN_STATE                                    0x4260 // port 0x4060
#define VAR_VIRIDIAN_CITY_STATE                                  0x4261 // port 0x4061
#define VAR_PEWTER_CITY_STATE                                    0x4262 // port 0x4062
#define VAR_CERULEAN_CITY_STATE                                  0x4263 // port 0x4063
#define VAR_VERMILION_CITY_STATE                                 0x4264 // port 0x4064
#define VAR_LAVENDER_TOWN_STATE                                  0x4265 // port 0x4065
#define VAR_CELADON_CITY_STATE                                   0x4266 // port 0x4066
#define VAR_SAFFRON_CITY_STATE                                   0x4267 // port 0x4067
#define VAR_FUCHSIA_CITY_STATE                                   0x4268 // port 0x4068
#define VAR_SPROUT_TOWER                                         0x4269 // port 0x4069
#define VAR_VIOLET_CITY_KIMONO_GIRL                              0x426a // port 0x406a
#define VAR_SLOWPOKE_TAIL                                        0x426b // port 0x406b
#define VAR_ILEX_FOREST_FARFETCHD                                0x426c // port 0x406c
#define VAR_ELEVATOR                                             0x426d // port 0x406d
#define VAR_TRAIN                                                0x426e // port 0x406e
#define VAR_LUGIA_OR_HOOH                                        0x426f // port 0x406f
#define VAR_KENYA                                                0x4270 // port 0x4070
#define VAR_BUG_CONTEST_STATE                                    0x4271 // port 0x4071
#define VAR_ECRUTEAK_CITY_THEATER                                0x4272 // port 0x4072
#define VAR_ROUTE39_BARN                                         0x4273 // port 0x4073
#define VAR_RUINSOFALPH_STATE                                    0x4274 // port 0x4074
#define VAR_SHUCKIE                                              0x4275 // port 0x4075
#define VAR_GETFLY                                               0x4276 // port 0x4076
#define VAR_ROCKET_HIDEOUT_STATUE_1                              0x4277 // port 0x4077
#define VAR_ROCKET_HIDEOUT_STATUE_2                              0x4278 // port 0x4078
#define VAR_ROCKET_HIDEOUT_STATUE_3                              0x4279 // port 0x4079
#define VAR_ROCKET_HIDEOUT_STATUE_4                              0x427a // port 0x407a
#define VAR_ROCKET_HIDEOUT_STATUE_5                              0x427b // port 0x407b
#define VAR_ROCKET_PASSWORD                                      0x427c // port 0x407c
#define VAR_ELECTRODES_FAINTED                                   0x427d // port 0x407d
#define VAR_LAKE_OF_RAGE_FISHERMAN                               0x427e // port 0x407e
#define VAR_BLACKTHORN_GYM_STATE                                 0x427f // port 0x407f
#define VAR_DRAGONS_DEN_QUIZ                                     0x4280 // port 0x4080
#define VAR_ROUTE27_STATE                                        0x4281 // port 0x4081
#define VAR_LEAGUE_STATE                                         0x4282 // port 0x4082
#define VAR_TIME_BASED_ENCOUNTER                                 0x4283 // port 0x4083
#define VAR_ICE_PATH_STATE                                       0x4284 // port 0x4084
#define VAR_SSAQUA_STATE                                         0x4285 // port 0x4085
#define VAR_CLEFAIRY_DOLL_STATE                                  0x4286 // port 0x4086
#define VAR_FAN_CLUB_GUY                                         0x428b // port 0x408b
#define VAR_FAN_CLUB_CLEFAIRY                                    0x428c // port 0x408c
#define VAR_KANTO_ROCKET_STORY_STATE                             0x428d // port 0x408d
#define VAR_SUICUNE_ENCOUNTERS                                   0x428e // port 0x408e
#define VAR_BILLS_GRANDPA                                        0x428f // port 0x408f
#define VAR_NUM_BADGES                                           0x4290 // port 0x4090
#define VAR_KANTO_SAFARI_ZONE_PROGRESS                           0x4291 // port 0x4091
#define VAR_BAOBA_QUEST_STATE                                    0x4292 // port 0x4092
#define VAR_CINNABAR_ISLAND_STATE                                0x4293 // port 0x4093
#define VAR_MT_SILVER_STATE                                      0x4294 // port 0x4094
#define VAR_EMBEDDED_TOWER                                       0x4296 // port 0x4096
#define VAR_TOHJO_FALLS_GIOVANNI_STATE                           0x4298 // port 0x4098
#define VAR_ROUTE22_GIOVANNI_STATE                               0x429a // port 0x409a
#define VAR_ROUTE27_BAOBA_CALL                                   0x429b // port 0x409b
#define VAR_NUZLOCKE_ENCOUNTERS_1                                0x42b8 // port 0x40b8
#define VAR_NUZLOCKE_ENCOUNTERS_2                                0x42b9 // port 0x40b9
#define VAR_NUZLOCKE_ENCOUNTERS_3                                0x42ba // port 0x40ba
#define VAR_NUZLOCKE_ENCOUNTERS_4                                0x42bb // port 0x40bb
#define VAR_NUZLOCKE_CATCHES_1                                   0x42bc // port 0x40bc
#define VAR_NUZLOCKE_CATCHES_2                                   0x42bd // port 0x40bd
#define VAR_NUZLOCKE_CATCHES_3                                   0x42be // port 0x40be
#define VAR_NUZLOCKE_CATCHES_4                                   0x42bf // port 0x40bf
#define VAR_ROUTE_NUMBER                                         0x42db // port 0x40db
#define VAR_SILVER_POSTGAME_STATE                                0x42e4 // port 0x40e4
#define VAR_DEBUG_OPTIONS                                        0x42e5 // port 0x40e5
#define VAR_SUICUNE_EVENT                                        0x42f7 // port 0x40f7
#define VAR_ENTEI_EVENT                                          0x42f8 // port 0x40f8
#define VAR_RAIKOU_EVENT                                         0x42f9 // port 0x40f9
#define VAR_SURF_MON_SLOT                                        0x42fd // port 0x40fd
#define VAR_FREEZE_SURF_BLOB                                     0x42fe // port 0x40fe
#define VAR_GARBAGEVAR                                           0x42ff // port 0x40ff

#endif // GUARD_CONSTANTS_VARS_JOHTO_H
