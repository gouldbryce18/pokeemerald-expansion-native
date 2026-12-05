// Pokémon Universe: learnsets that grow region by region (include/universe_learnsets.h;
// docs/plans/emerald-legacy.md, "Learnsets that grow region by region").
#include "global.h"
#include "event_data.h"
#include "pokemon.h"
#include "regions.h"
#include "region_info.h"
#include "universe_learnsets.h"
#include "constants/moves.h"
#include "constants/regions.h"
#include "constants/universe.h"

STATIC_ASSERT(FLAG_REGION_STARTED_START > FLAG_REGION_CLEARED_START + MAX_REGIONS, RegionStartedAfterCleared);
STATIC_ASSERT(FLAG_REGION_STARTED_START + MAX_REGIONS <= UNIVERSE_FLAGS_USED_END, RegionStartedFlagsFit);

#define GENERATIONS_COUNT 9
#define LATEST_ONLY (1u << GENERATIONS_COUNT)

// Each region's generation; a region not listed has none (0)
static const u8 sRegionGeneration[MAX_REGIONS + 1] =
{
    [REGION_KANTO] = 1,
    [REGION_JOHTO] = 2,
    [REGION_HOENN] = 3,
    [REGION_SINNOH] = 4,
    [REGION_UNOVA] = 5,
    [REGION_KALOS] = 6,
    [REGION_ALOLA] = 7,
    [REGION_GALAR] = 8,
    [REGION_HISUI] = 8,
    [REGION_PALDEA] = 9,
};

static const struct LevelUpMove *const *const sLevelUpLearnsets[GENERATIONS_COUNT + 1] =
{
    NULL,
    gLevelUpLearnsetsGen1,
    gLevelUpLearnsetsGen2,
    gLevelUpLearnsetsGen3,
    gLevelUpLearnsetsGen4,
    gLevelUpLearnsetsGen5,
    gLevelUpLearnsetsGen6,
    gLevelUpLearnsetsGen7,
    gLevelUpLearnsetsGen8,
    gLevelUpLearnsetsGen9,
};

static bool32 IsRegionStarted(enum Region region)
{
    return FlagGet(FLAG_REGION_STARTED_START + region) || IsRegionCleared(region) || region == GetCurrentRegion();
}

u32 GetUnlockedGenerations(void)
{
    if (TESTING)
        return LATEST_ONLY; // expansion's tests: its learnsets as they are
    u32 generations = 0;
    for (u32 region = 1; region <= MAX_REGIONS; region++)
    {
        if (sRegionGeneration[region] != 0 && IsRegionStarted(region))
            generations |= 1u << sRegionGeneration[region];
    }
    return generations != 0 ? generations : LATEST_ONLY;
}

void MarkCurrentRegionStarted(void)
{
    enum Region region = GetCurrentRegion();
    if (region != REGION_NONE && region <= MAX_REGIONS)
        FlagSet(FLAG_REGION_STARTED_START + region);
}

// A species' place in the tables (the same in every generation's), from its gen 9 learnset
static u32 GetLearnsetIndex(enum Species species)
{
    static u16 sIndex[NUM_SPECIES]; // index + 1; 0 not looked up yet; 0xFFFF none
    if (species >= NUM_SPECIES)
        return 0xFFFF;
    if (sIndex[species] == 0)
    {
        const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(species);
        sIndex[species] = 0xFFFF;
        for (u32 i = 0; i < gLevelUpLearnsetsCount; i++)
        {
            if (gLevelUpLearnsetsGen9[i] == learnset)
            {
                sIndex[species] = i + 1;
                break;
            }
        }
    }
    return sIndex[species] == 0xFFFF ? 0xFFFF : sIndex[species] - 1u;
}

// The merged lists: a few kept, as a caller may look up a second species while using the first
#define MERGED_MAX 255
struct MergedLearnset
{
    u16 species;
    u16 generations;
    struct LevelUpMove moves[MERGED_MAX + 1];
};
static struct MergedLearnset sMerged[4];
static u8 sNextMerged;

static void AddMove(struct MergedLearnset *merged, u32 *count, const struct LevelUpMove *add)
{
    for (u32 i = 0; i < *count; i++)
    {
        if (merged->moves[i].move == add->move)
        {
            if (add->level < merged->moves[i].level)
                merged->moves[i].level = add->level;
            return;
        }
    }
    if (*count < MERGED_MAX)
        merged->moves[(*count)++] = *add;
}

const struct LevelUpMove *GetPlayerLevelUpLearnset(enum Species species)
{
    u32 generations = GetUnlockedGenerations();
    if (generations == LATEST_ONLY)
        return GetSpeciesLevelUpLearnset(species);
    u32 index = GetLearnsetIndex(species);
    if (index == 0xFFFF)
        return GetSpeciesLevelUpLearnset(species);

    for (u32 i = 0; i < ARRAY_COUNT(sMerged); i++)
    {
        if (sMerged[i].species == species && sMerged[i].generations == generations)
            return sMerged[i].moves;
    }

    struct MergedLearnset *merged = &sMerged[sNextMerged];
    sNextMerged = (sNextMerged + 1) % ARRAY_COUNT(sMerged);
    u32 count = 0;
    for (u32 gen = 1; gen <= GENERATIONS_COUNT; gen++)
    {
        if (!(generations & (1u << gen)))
            continue;
        const struct LevelUpMove *learnset = sLevelUpLearnsets[gen][index];
        for (u32 i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
            AddMove(merged, &count, &learnset[i]);
    }
    // By level, keeping the order of moves of the same level (an insertion sort)
    for (u32 i = 1; i < count; i++)
    {
        struct LevelUpMove move = merged->moves[i];
        u32 j = i;
        while (j > 0 && merged->moves[j - 1].level > move.level)
        {
            merged->moves[j] = merged->moves[j - 1];
            j--;
        }
        merged->moves[j] = move;
    }
    merged->moves[count].move = LEVEL_UP_MOVE_END;
    merged->moves[count].level = 0;
    merged->species = species;
    merged->generations = generations;
    return merged->moves;
}

static const struct TeachableGenerationsEntry *GetTeachableGenerations(enum Species species)
{
    static u16 sIndex[NUM_SPECIES]; // as GetLearnsetIndex's
    if (species >= NUM_SPECIES)
        return NULL;
    if (sIndex[species] == 0)
    {
        const u16 *teachable = GetSpeciesTeachableLearnset(species);
        sIndex[species] = 0xFFFF;
        for (u32 i = 0; i < gTeachableGenerationsCount; i++)
        {
            if (gTeachableGenerations[i].teachableLearnset == teachable)
            {
                sIndex[species] = i + 1;
                break;
            }
        }
    }
    return sIndex[species] == 0xFFFF ? NULL : &gTeachableGenerations[sIndex[species] - 1];
}

bool32 CanTmTeachMoveNow(enum Species species, enum Move move)
{
    if (TESTING || IsMoveHM(move)) // HMs: no region may lack a Pokémon for Surf or Rock Smash
        return TRUE;
    const struct TeachableGenerationsEntry *entry = GetTeachableGenerations(species);
    if (entry == NULL)
        return TRUE; // no game data for it: as expansion says
    u32 generations = GetUnlockedGenerations();
    // A species of none of the unlocked generations' games: its first games' rules
    if (!(entry->present & generations))
        generations = entry->present & -entry->present;
    for (u32 i = 0; entry->moves[i].move != MOVE_UNAVAILABLE; i++)
    {
        if (entry->moves[i].move == move)
            return (entry->moves[i].generations & generations) != 0;
    }
    return TRUE; // a move no game gave it (expansion's own additions): as expansion says
}
