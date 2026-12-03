#ifndef GUARD_UNIVERSE_H
#define GUARD_UNIVERSE_H

// Pokémon Universe: which region the game began in, and the rival's name.
// A game begun in Kanto (NEW_GAME_IN_KANTO, config/general.h) opens as FireRed does,
// with Red or Leaf; one begun in Hoenn (quickstart) as Emerald's, with Brendan or May.
// Both are kept in SaveBlock3, beside Kanto's flags, so Emerald's SaveBlock1 is unchanged.

#include "global.h"
#include "constants/regions.h"

// The region the next new game begins in: New Game sets REGION_KANTO, quickstart
// REGION_HOENN. NewGameInitData copies it into the save.
extern u8 gNewGameRegion;

static inline bool32 IsKantoPlayer(void)
{
#if IS_FRLG
    return TRUE;
#else
    return gSaveBlock3Ptr->playerRegion == REGION_KANTO;
#endif
}

static inline u8 *GetRivalNamePtr(void)
{
#if IS_FRLG
    return gSaveBlock1Ptr->rivalName;
#else
    return gSaveBlock3Ptr->rivalName;
#endif
}

#endif // GUARD_UNIVERSE_H
