#ifndef GUARD_REGIONS_H
#define GUARD_REGIONS_H

#include "global.h"
#include "constants/regions.h"

enum KantoSubRegion GetKantoSubregion(u32 mapSecId);
enum JohtoSubRegion GetJohtoSubregion(u32 mapSecId);
// Pokémon Universe: the sub-region of the map the player is in, within GetCurrentRegion()
// (enum KantoSubRegion, enum JohtoSubRegion; 0 for a region without sub-regions).
u32 GetCurrentSubregion(void);

// The region a map section belongs to (a Pokémon's "met at", the region map's cursor).
static inline enum Region GetRegionForSectionId(u32 sectionId)
{
    if (sectionId >= KANTO_MAPSEC_START && sectionId < MAPSEC_SPECIAL_AREA)
        return REGION_KANTO;
    if (sectionId >= JOHTO_MAPSEC_START && sectionId <= JOHTO_MAPSEC_END)
        return REGION_JOHTO;
    return REGION_HOENN;
}

// Pokémon Universe: the region the player is in, from the map header (map.json's "region";
// docs/REGION_TEMPLATE.md).
static inline enum Region GetCurrentRegion(void)
{
    if (gMapHeader.region != REGION_NONE)
        return gMapHeader.region;
    return GetRegionForSectionId(gMapHeader.regionMapSectionId);
}

// Pokémon Universe: a hidden item's flag (asm/macros/map.inc, bg_hidden_item_event): with bit
// 12 set, its place in the current map's region's block; else Emerald's, as before.
static inline u16 GetHiddenItemFlag(u32 hiddenItemId)
{
    if (hiddenItemId & 0x1000)
        return REGION_FLAGS_START(GetCurrentRegion()) + (hiddenItemId & 0xFFF);
    return hiddenItemId + FLAG_HIDDEN_ITEMS_START;
}

#endif // GUARD_REGIONS_H
