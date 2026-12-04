#ifndef GUARD_REGION_SAVE_H
#define GUARD_REGION_SAVE_H

// Pokémon Universe: each region's own saved data (its story flags and vars, and later
// whatever else belongs to it), in sectors of their own in every save slot
// (SECTOR_ID_REGIONS_START..END, include/save.h; docs/DECISIONS.md, "A save sized for
// the whole game").
//
// Every region of enum Region has a fixed space of REGION_SAVE_SIZE bytes, whether or
// not it is in the game yet, so adding a region moves nothing and a save stays valid.
// Hoenn's story is still Emerald's, in SaveBlock1; its space is kept for later use.

#include "global.h"
#include "save.h"
#include "pokemon.h"
#include "constants/regions.h"
#include "constants/opponents.h"

#define REGION_SAVE_SECTORS 2
#define REGION_SAVE_SIZE    (REGION_SAVE_SECTORS * SECTOR_DATA_SIZE)
#define NUM_SAVE_REGIONS    (REGIONS_COUNT - 1) // every enum Region but REGION_NONE

// A region's space: index (region - 1).
#define REGION_SAVE_INDEX(region) ((region) - 1)

#if !IS_FRLG
// Kanto: its own flags and vars (constants/flags_kanto.h, vars_kanto.h)
struct KantoSaveData
{
    u8 flags[ROUND_BITS_TO_BYTES(KANTO_FLAGS_END - KANTO_FLAGS_START + 1)];
    u16 vars[KANTO_VARS_COUNT];
    // Added after the rest (docs/REGION_TEMPLATE.md), so an older save reads them as zero.
    u8 trainerFlags[ROUND_BITS_TO_BYTES(KANTO_TRAINERS_COUNT)]; // KANTO_TRAINER_FLAGS_START..END
};

// Johto: the Gen 2 port's own flags and vars (constants/flags_johto.h, vars_johto.h),
// for Johto and the Kanto of the Gen 2 story
struct JohtoSaveData
{
    u8 flags[ROUND_BITS_TO_BYTES(JOHTO_FLAGS_END - JOHTO_FLAGS_START + 1)];
    u16 vars[JOHTO_VARS_COUNT];
    u8 rivalName[PLAYER_NAME_LENGTH + 1];
    u8 trainerFlags[ROUND_BITS_TO_BYTES(JOHTO_TRAINERS_COUNT)]; // JOHTO_TRAINER_FLAGS_START..END
    // The Bug-Catching Contest (src/bug_contest.c): the Pokémon left with the attendant, and the
    // lead's identity. Added after the rest, so an older save reads them as zero: none held.
    struct Pokemon bugContestHeldMons[PARTY_SIZE - 1];
    u32 bugContestLeadPersonality;
    u32 bugContestLeadOtId;
};
#endif

union RegionSaveData
{
#if !IS_FRLG
    struct KantoSaveData kanto;
    struct JohtoSaveData johto;
#endif
    u8 space[REGION_SAVE_SIZE];
};

struct SaveRegions
{
    union RegionSaveData region[NUM_SAVE_REGIONS];
};

// Not in EWRAM, which has no room for it: an ordinary variable, which the native build
// keeps below 4 GiB like the rest of the game's memory (CLAUDE.md H12).
extern struct SaveRegions gSaveRegions;

#if !IS_FRLG
#define gKantoSave (gSaveRegions.region[REGION_SAVE_INDEX(REGION_KANTO)].kanto)
#define gJohtoSave (gSaveRegions.region[REGION_SAVE_INDEX(REGION_JOHTO)].johto)
#endif

// New game: every region's space is zero.
void ClearSaveRegions(void);

#endif // GUARD_REGION_SAVE_H
