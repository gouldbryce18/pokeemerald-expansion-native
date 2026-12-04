#ifndef GUARD_CONSTANTS_REGIONS_H
#define GUARD_CONSTANTS_REGIONS_H

// Core-series regions
enum Region
{
    REGION_NONE,
    REGION_KANTO,
    REGION_JOHTO,
    REGION_HOENN,
    REGION_SINNOH,
    REGION_UNOVA,
    REGION_KALOS,
    REGION_ALOLA,
    REGION_GALAR,
    REGION_HISUI,
    REGION_PALDEA,
    REGIONS_COUNT,
};

// Pokémon Universe: each region's fixed slots (docs/REGION_TEMPLATE.md). Region r's flags are a
// block of 4096: its story flags first, its trainers' "beaten" flags in the last 1024. Hoenn
// (Emerald) keeps Emerald's own numbers; its slots stay empty. Flags 0x4000-0x5FFF are not used
// (special flags, the test build's flags). The generated headers write these as plain numbers.
#define REGION_FLAGS_BASE               0x6000
#define REGION_FLAGS_SIZE               0x1000
#define REGION_FLAGS_START(r)           (REGION_FLAGS_BASE + ((r) - 1) * REGION_FLAGS_SIZE)
#define REGION_STORY_FLAGS_COUNT        0xC00
#define REGION_TRAINER_FLAGS_START(r)   (REGION_FLAGS_START(r) + REGION_STORY_FLAGS_COUNT)
#define REGION_TRAINERS_MAX             (REGION_FLAGS_SIZE - REGION_STORY_FLAGS_COUNT)
#define REGION_VARS_START(r)            (0x4100 + ((r) - 1) * 0x100)
#define REGION_VARS_SIZE                0x100
#define REGION_TRAINERS_START(r)        ((r) * 0x1000)

// Pokémon Universe: Johto's sub-regions (the Gen 2 story's Johto and Kanto, docs/REGION_TEMPLATE.md)
enum JohtoSubRegion
{
    JOHTO_SUBREGION_JOHTO,
    JOHTO_SUBREGION_KANTO,
    JOHTO_SUBREGION_COUNT
};

enum KantoSubRegion
{
    KANTO_SUBREGION_KANTO,
    KANTO_SUBREGION_SEVII123,
    KANTO_SUBREGION_SEVII45,
    KANTO_SUBREGION_SEVII67,
    KANTO_SUBREGION_COUNT
};

#endif  // GUARD_CONSTANTS_REGIONS_H
