#ifndef GUARD_CONSTANTS_UNIVERSE_H
#define GUARD_CONSTANTS_UNIVERSE_H

// Pokémon Universe: the universe's flags and vars (docs/UNIVERSE_DECISIONS.md, "The same numbers
// in every region"): things of the whole journey, the same wherever the player is, kept in the
// save's universe part (include/region_save.h). This file is the one place they are numbered;
// a name here is left out of the generated region headers (tools/universe/gen_kanto_ids.py).
// Flags UNIVERSE_FLAGS_START (0x7000).., vars UNIVERSE_VARS_START (0x4200)..
// Plain numbers: scripts pass flags to macros without commas.

// Flags
// The Union Room's players (FRLG's numbers once; the Union Room is in every region)
#define FLAG_HIDE_UNION_ROOM_PLAYER_1               0x7000
#define FLAG_HIDE_UNION_ROOM_PLAYER_2               0x7001
#define FLAG_HIDE_UNION_ROOM_PLAYER_3               0x7002
#define FLAG_HIDE_UNION_ROOM_PLAYER_4               0x7003
#define FLAG_HIDE_UNION_ROOM_PLAYER_5               0x7004
#define FLAG_HIDE_UNION_ROOM_PLAYER_6               0x7005
#define FLAG_HIDE_UNION_ROOM_PLAYER_7               0x7006
#define FLAG_HIDE_UNION_ROOM_PLAYER_8               0x7007
// The start menu, opened anywhere
#define FLAG_OPENED_START_MENU                      0x7008
// The trainer card
#define FLAG_SYS_SET_TRAINER_CARD_PROFILE           0x7009
// Fast Heal (Emerald Legacy): set by the first heal at any Pokémon Center; after it, nurses heal
// without the question and the long lines (data/scripts/pkmn_center_nurse*.inc)
#define FLAG_NURSE_FAST_HEAL                        0x700A
// A region's Champion beaten (its Hall of Fame): FLAG_REGION_CLEARED_START + the region's number,
// 16 flags for MAX_REGIONS regions (asserted in src/regions.c). IsCurrentRegionCleared reads it.
#define FLAG_REGION_CLEARED_START                   0x7010
#define FLAG_REGION_CLEARED_KANTO                   0x7011
#define FLAG_REGION_CLEARED_JOHTO                   0x7012
#define FLAG_REGION_CLEARED_HOENN                   0x7013
// (regions 1..MAX_REGIONS: up to 0x7020)
// A region the player has been in: FLAG_REGION_STARTED_START + the region's number, set when a
// map of the region loads (src/universe_learnsets.c). Its generation's learnsets and TMs are
// then the player's Pokémon's (docs/plans/emerald-legacy.md, "Learnsets that grow by region").
#define FLAG_REGION_STARTED_START                   0x7030
#define UNIVERSE_FLAGS_USED_END                     0x704F

// Vars
// The trainer card (src/trainer_card.c), shown anywhere
#define VAR_TRAINER_CARD_MON_ICON_1                 0x4200
#define VAR_TRAINER_CARD_MON_ICON_2                 0x4201
#define VAR_TRAINER_CARD_MON_ICON_3                 0x4202
#define VAR_TRAINER_CARD_MON_ICON_4                 0x4203
#define VAR_TRAINER_CARD_MON_ICON_5                 0x4204
#define VAR_TRAINER_CARD_MON_ICON_6                 0x4205
#define VAR_TRAINER_CARD_MON_ICON_TINT_IDX          0x4206
#define VAR_HOF_BRAG_STATE                          0x4207
#define VAR_EGG_BRAG_STATE                          0x4208
#define VAR_LINK_WIN_BRAG_STATE                     0x4209
#define UNIVERSE_VARS_USED_END                      0x4209

// The trade-evolution NPC's answers (TradeEvolutionNpc_Check, src/universe_trade_evolution.c)
#define TRADE_EVO_NPC_NO             0 // it does not evolve by trading
#define TRADE_EVO_NPC_EVOLVES        1 // it evolves now (with its partner, for Karrablast/Shelmet)
#define TRADE_EVO_NPC_NEEDS_PARTNER  2 // it evolves only traded for another species (gStringVar1)
#define TRADE_EVO_NPC_NEEDS_ITEM     3 // it evolves by trading while holding an item it lacks

#endif // GUARD_CONSTANTS_UNIVERSE_H
