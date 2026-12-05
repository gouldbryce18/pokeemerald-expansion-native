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

// Pokémon Universe: room for 16 regions (region numbers 1-16; enum Region names the ones planned).
#define MAX_REGIONS 16

// Pokémon Universe: the same numbers in every region (docs/UNIVERSE_DECISIONS.md, "The same numbers
// in every region"). A region's story flags, trainers' "beaten" flags, vars and trainer ids use
// these ranges; which region's they are is the region of the map the player is on
// (GetDataRegion, src/regions.c), or the one a script or the code names (`setflag_in`,
// FlagGetIn). Hoenn (Emerald) keeps Emerald's own numbers and has no data here.
// Flags 0x4000-0x5FFF are not used (special flags, the test build's flags).
// The generated headers write these as plain numbers.
#define REGION_FLAGS_START              0x6000
#define REGION_FLAGS_SIZE               0x1000
#define REGION_STORY_FLAGS_COUNT        0xC00
#define REGION_TRAINER_FLAGS_START      (REGION_FLAGS_START + REGION_STORY_FLAGS_COUNT)
#define REGION_TRAINERS_MAX             (REGION_FLAGS_SIZE - REGION_STORY_FLAGS_COUNT)
#define REGION_VARS_START               0x4100
#define REGION_VARS_SIZE                0x100
#define REGION_TRAINERS_START           0x1000

// Pokémon Universe: the universe's flags and vars, the same everywhere: the journey's own things
// (the trainer card, the Union Room, "beat every Champion"), kept in the save's universe part.
#define UNIVERSE_FLAGS_START            0x7000
#define UNIVERSE_FLAGS_SIZE             0x1000
#define UNIVERSE_VARS_START             0x4200
#define UNIVERSE_VARS_SIZE              0x100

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
