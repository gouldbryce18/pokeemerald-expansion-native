#ifndef GUARD_JOHTO_H
#define GUARD_JOHTO_H

// Pokémon Universe: what Johto's imported scripts (from the Gen 2 port, tools/universe/import_gs.py)
// call that is not in expansion.

#include "global.h"
#include "constants/regions.h"
#include "fieldmap.h"

// The Gen 2 maps (Johto and its Kanto) are Johto's: the map header's region.
static inline bool32 IsGen2Map(void)
{
    return gMapHeader.region == REGION_JOHTO;
}

// The Gen 2 rival's name, kept in Johto's save space (not Kanto's rival, Blue).
const u8 *GetJohtoRivalName(void);

struct ScriptContext;
void RemoveNamedMon(struct ScriptContext *ctx); // callnative of removenamedmon
void GiveNamedMon(struct ScriptContext *ctx);   // callnative of givenamedmon
void GiveOddEgg(struct ScriptContext *ctx);     // callnative of giveoddegg
void RemoveGenericMon(struct ScriptContext *ctx); // callnative of removegenericmon
void BaobaCheckMon(struct ScriptContext *ctx);   // callnative of baobacheckmon
bool8 CheckCelebi(void);                         // special: Tohjo Falls' Celebi event

#endif // GUARD_JOHTO_H
