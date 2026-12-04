#include "global.h"
#include "event_data.h"
#include "region_save.h"
#include "regions.h"
#include "constants/trainers.h"
#include "pokedex.h"

#define SPECIAL_FLAGS_SIZE  (NUM_SPECIAL_FLAGS / 8)  // 8 flags per byte
#define TEMP_FLAGS_SIZE     (NUM_TEMP_FLAGS / 8)
#define DAILY_FLAGS_SIZE    (NUM_DAILY_FLAGS / 8)
#define TEMP_VARS_SIZE      (NUM_TEMP_VARS * 2)      // 1/2 var per byte

EWRAM_DATA u16 gSpecialVar_0x8000 = 0;
EWRAM_DATA u16 gSpecialVar_0x8001 = 0;
EWRAM_DATA u16 gSpecialVar_0x8002 = 0;
EWRAM_DATA u16 gSpecialVar_0x8003 = 0;
EWRAM_DATA u16 gSpecialVar_0x8004 = 0;
EWRAM_DATA u16 gSpecialVar_0x8005 = 0;
EWRAM_DATA u16 gSpecialVar_0x8006 = 0;
EWRAM_DATA u16 gSpecialVar_0x8007 = 0;
EWRAM_DATA u16 gSpecialVar_0x8008 = 0;
EWRAM_DATA u16 gSpecialVar_0x8009 = 0;
EWRAM_DATA u16 gSpecialVar_0x800A = 0;
EWRAM_DATA u16 gSpecialVar_0x800B = 0;
EWRAM_DATA u16 gSpecialVar_Result = 0;
EWRAM_DATA u16 gSpecialVar_LastTalked = 0;
EWRAM_DATA u16 gSpecialVar_Facing = 0;
EWRAM_DATA u16 gSpecialVar_MonBoxId = 0;
EWRAM_DATA u16 gSpecialVar_MonBoxPos = 0;
EWRAM_DATA u16 gSpecialVar_Unused_0x8014 = 0;
EWRAM_DATA static u8 sSpecialFlags[SPECIAL_FLAGS_SIZE] = {0};

#if TESTING
#define TEST_FLAGS_SIZE     1
#define TEST_VARS_SIZE      8
EWRAM_DATA static u8 sTestFlags[TEST_FLAGS_SIZE] = {0};
EWRAM_DATA static u16 sTestVars[TEST_VARS_SIZE] = {0};
#endif // TESTING

extern u16 *const gSpecialVars[];

const u16 gBadgeFlags[NUM_BADGES] =
{
    FLAG_BADGE01_GET,
    FLAG_BADGE02_GET,
    FLAG_BADGE03_GET,
    FLAG_BADGE04_GET,
    FLAG_BADGE05_GET,
    FLAG_BADGE06_GET,
    FLAG_BADGE07_GET,
    FLAG_BADGE08_GET,
};

#if !IS_FRLG
// Pokémon Universe: each region's flags, vars and trainers in its slots (docs/REGION_TEMPLATE.md).
STATIC_ASSERT(REGION_FLAGS_BASE > SPECIAL_FLAGS_END, RegionFlagsAboveSpecialFlags);
STATIC_ASSERT(KANTO_FLAGS_START == REGION_FLAGS_START(REGION_KANTO)
           && KANTO_FLAGS_END < REGION_FLAGS_START(REGION_KANTO) + REGION_STORY_FLAGS_COUNT, KantoFlagsInItsSlot);
STATIC_ASSERT(KANTO_VARS_START == REGION_VARS_START(REGION_KANTO) && KANTO_VARS_START > VARS_END
           && KANTO_VARS_END < REGION_VARS_START(REGION_KANTO) + REGION_VARS_SIZE, KantoVarsInItsSlot);
STATIC_ASSERT(sizeof(struct KantoSaveData) <= REGION_SAVE_SIZE - REGION_COMMON_SIZE
           && sizeof(struct JohtoSaveData) <= REGION_SAVE_SIZE - REGION_COMMON_SIZE
           && sizeof(struct RegionCommonSave) <= REGION_COMMON_SIZE, RegionsOwnDataClearOfCommonPart);
// The common part's systemFlags are SYSTEM_FLAGS + 0x00..0x0F, on a byte so FlagSet's id & 7 holds.
STATIC_ASSERT(SYSTEM_FLAGS % 8 == 0 && FLAG_SYS_POKEMON_GET - SYSTEM_FLAGS < 16
           && FLAG_BADGE08_GET - SYSTEM_FLAGS < 16, RegionSystemFlagsFit);
STATIC_ASSERT(KANTO_TRAINER_FLAGS_START == REGION_TRAINER_FLAGS_START(REGION_KANTO)
           && KANTO_TRAINERS_COUNT <= REGION_TRAINERS_MAX, KantoTrainerFlagsInItsSlot);
STATIC_ASSERT(KANTO_TRAINERS_START == REGION_TRAINERS_START(REGION_KANTO)
           && REGION_TRAINERS_START(REGION_KANTO) > TRAINER_PARTNER(PARTNER_COUNT), KantoTrainerIdsClashWithNoOthers);
STATIC_ASSERT(JOHTO_FLAGS_START == REGION_FLAGS_START(REGION_JOHTO)
           && JOHTO_FLAGS_END < REGION_FLAGS_START(REGION_JOHTO) + REGION_STORY_FLAGS_COUNT, JohtoFlagsInItsSlot);
STATIC_ASSERT(JOHTO_VARS_START == REGION_VARS_START(REGION_JOHTO)
           && JOHTO_VARS_END < REGION_VARS_START(REGION_JOHTO) + REGION_VARS_SIZE, JohtoVarsInItsSlot);
STATIC_ASSERT(JOHTO_TRAINER_FLAGS_START == REGION_TRAINER_FLAGS_START(REGION_JOHTO)
           && JOHTO_TRAINERS_COUNT <= REGION_TRAINERS_MAX, JohtoTrainerFlagsInItsSlot);
STATIC_ASSERT(JOHTO_TRAINERS_START == REGION_TRAINERS_START(REGION_JOHTO)
           && REGION_TRAINERS_START(REGION_JOHTO) > TRAINER_PARTNER(PARTNER_COUNT)
           && REGION_TRAINERS_START(REGIONS_COUNT) <= TRAINER_SECRET_BASE, RegionTrainerIdsClashWithNoOthers);
#if TESTING
STATIC_ASSERT(REGION_FLAGS_BASE > TESTING_FLAGS_START + 8, RegionFlagsAboveTestingFlags);
#endif
#endif

void InitEventData(void)
{
    memset(gSaveBlock1Ptr->flags, 0, sizeof(gSaveBlock1Ptr->flags));
    memset(gSaveBlock1Ptr->vars, 0, sizeof(gSaveBlock1Ptr->vars));
    memset(sSpecialFlags, 0, sizeof(sSpecialFlags));
#if !IS_FRLG
    memset(gKantoSave.flags, 0, sizeof(gKantoSave.flags));
    memset(gKantoSave.vars, 0, sizeof(gKantoSave.vars));
    memset(gJohtoSave.flags, 0, sizeof(gJohtoSave.flags));
    memset(gJohtoSave.vars, 0, sizeof(gJohtoSave.vars));
#endif
}

void ClearTempFieldEventData(void)
{
    memset(&gSaveBlock1Ptr->flags[TEMP_FLAGS_START / 8], 0, TEMP_FLAGS_SIZE);
    memset(&gSaveBlock1Ptr->vars[TEMP_VARS_START - VARS_START], 0, TEMP_VARS_SIZE);
    FlagClear(FLAG_SYS_ENC_UP_ITEM);
    FlagClear(FLAG_SYS_ENC_DOWN_ITEM);
    FlagClear(FLAG_SYS_USE_STRENGTH);
    FlagClear(FLAG_SYS_CTRL_OBJ_DELETE);
    FlagClear(FLAG_NURSE_UNION_ROOM_REMINDER);
}

void ClearDailyFlags(void)
{
    memset(&gSaveBlock1Ptr->flags[DAILY_FLAGS_START / 8], 0, DAILY_FLAGS_SIZE);
}

void DisableNationalPokedex(void)
{
    u16 *nationalDexVar = GetVarPointer(VAR_NATIONAL_DEX);
    gSaveBlock2Ptr->pokedex.nationalMagic = 0;
    *nationalDexVar = 0;
    FlagClear(FLAG_SYS_NATIONAL_DEX);
}

void EnableNationalPokedex(void)
{
    u16 *nationalDexVar = GetVarPointer(VAR_NATIONAL_DEX);
    gSaveBlock2Ptr->pokedex.nationalMagic = 0xDA;
    *nationalDexVar = 0x302;
    FlagSet(FLAG_SYS_NATIONAL_DEX);
    gSaveBlock2Ptr->pokedex.mode = DEX_MODE_NATIONAL;
    gSaveBlock2Ptr->pokedex.order = 0;
    ResetPokedexScrollPositions();
}

bool32 IsNationalPokedexEnabled(void)
{
    if (gSaveBlock2Ptr->pokedex.nationalMagic == 0xDA && VarGet(VAR_NATIONAL_DEX) == 0x302 && FlagGet(FLAG_SYS_NATIONAL_DEX))
        return TRUE;
    else
        return FALSE;
}

bool32 IsMysteryEventEnabled(void)
{
    return FlagGet(FLAG_SYS_MYSTERY_EVENT_ENABLE);
}

bool32 IsMysteryGiftEnabled(void)
{
    return FlagGet(FLAG_SYS_MYSTERY_GIFT_ENABLE);
}

void ClearMysteryGiftFlags(void)
{
    FlagClear(FLAG_MYSTERY_GIFT_DONE);
    FlagClear(FLAG_MYSTERY_GIFT_1);
    FlagClear(FLAG_MYSTERY_GIFT_2);
    FlagClear(FLAG_MYSTERY_GIFT_3);
    FlagClear(FLAG_MYSTERY_GIFT_4);
    FlagClear(FLAG_MYSTERY_GIFT_5);
    FlagClear(FLAG_MYSTERY_GIFT_6);
    FlagClear(FLAG_MYSTERY_GIFT_7);
    FlagClear(FLAG_MYSTERY_GIFT_8);
    FlagClear(FLAG_MYSTERY_GIFT_9);
    FlagClear(FLAG_MYSTERY_GIFT_10);
    FlagClear(FLAG_MYSTERY_GIFT_11);
    FlagClear(FLAG_MYSTERY_GIFT_12);
    FlagClear(FLAG_MYSTERY_GIFT_13);
    FlagClear(FLAG_MYSTERY_GIFT_14);
    FlagClear(FLAG_MYSTERY_GIFT_15);
}

void ClearMysteryGiftVars(void)
{
    VarSet(VAR_GIFT_PICHU_SLOT, 0);
    VarSet(VAR_GIFT_UNUSED_1, 0);
    VarSet(VAR_GIFT_UNUSED_2, 0);
    VarSet(VAR_GIFT_UNUSED_3, 0);
    VarSet(VAR_GIFT_UNUSED_4, 0);
    VarSet(VAR_GIFT_UNUSED_5, 0);
    VarSet(VAR_GIFT_UNUSED_6, 0);
    VarSet(VAR_GIFT_UNUSED_7, 0);
}

void DisableResetRTC(void)
{
    VarSet(VAR_RESET_RTC_ENABLE, 0);
    FlagClear(FLAG_SYS_RESET_RTC_ENABLE);
}

void EnableResetRTC(void)
{
    VarSet(VAR_RESET_RTC_ENABLE, 0x920);
    FlagSet(FLAG_SYS_RESET_RTC_ENABLE);
}

bool32 CanResetRTC(void)
{
    if (FlagGet(FLAG_SYS_RESET_RTC_ENABLE) && VarGet(VAR_RESET_RTC_ENABLE) == 0x920)
        return TRUE;
    else
        return FALSE;
}

u16 *GetVarPointer(u16 id)
{
    if (id < VARS_START)
        return NULL;
#if !IS_FRLG
    // Pokémon Universe: the starter of the region the player is in (docs/REGION_TEMPLATE.md)
    else if (id == VAR_STARTER_MON && RegionKeepsOwnStory(GetCurrentRegion()))
        return &GetRegionCommonSave(GetCurrentRegion())->starter;
    else if (id >= KANTO_VARS_START && id <= KANTO_VARS_END)
        return &gKantoSave.vars[id - KANTO_VARS_START];
    else if (id >= JOHTO_VARS_START && id <= JOHTO_VARS_END)
        return &gJohtoSave.vars[id - JOHTO_VARS_START];
#endif
    else if (id < SPECIAL_VARS_START)
        return &gSaveBlock1Ptr->vars[id - VARS_START];
#if TESTING
    else if (id >= TESTING_VARS_START)
        return &sTestVars[id - TESTING_VARS_START];
#endif // TESTING
    else
        return gSpecialVars[id - SPECIAL_VARS_START];
}

u16 VarGet(u16 id)
{
    u16 *ptr = GetVarPointer(id);
    if (!ptr)
        return id;
    return *ptr;
}

u16 VarGetIfExist(u16 id)
{
    u16 *ptr = GetVarPointer(id);
    if (!ptr)
        return 65535;
    return *ptr;
}

bool8 VarSet(u16 id, u16 value)
{
    u16 *ptr = GetVarPointer(id);
    if (!ptr)
        return FALSE;
    *ptr = value;
    return TRUE;
}

u16 VarGetObjectEventGraphicsId(u8 id)
{
    return VarGet(VAR_OBJ_GFX_ID_0 + id);
}

#if !IS_FRLG
// Pokémon Universe: the storage of a flag in a region's block (docs/REGION_TEMPLATE.md): its story
// flags, then its trainers' "beaten" flags from REGION_STORY_FLAGS_COUNT on.
static u8 *GetRegionFlagPointer(u16 id)
{
    u32 region = REGION_KANTO + (id - REGION_FLAGS_BASE) / REGION_FLAGS_SIZE;
    u32 offset = (id - REGION_FLAGS_BASE) % REGION_FLAGS_SIZE;

    switch (region)
    {
    case REGION_KANTO:
        if (offset <= KANTO_FLAGS_END - KANTO_FLAGS_START)
            return &gKantoSave.flags[offset / 8];
        offset -= REGION_STORY_FLAGS_COUNT;
        if (offset < KANTO_TRAINERS_COUNT) // also false below REGION_STORY_FLAGS_COUNT (wraps)
            return &gKantoSave.trainerFlags[offset / 8];
        break;
    case REGION_JOHTO:
        if (offset <= JOHTO_FLAGS_END - JOHTO_FLAGS_START)
            return &gJohtoSave.flags[offset / 8];
        offset -= REGION_STORY_FLAGS_COUNT;
        if (offset < JOHTO_TRAINERS_COUNT) // also false below REGION_STORY_FLAGS_COUNT (wraps)
            return &gJohtoSave.trainerFlags[offset / 8];
        break;
    }
    return NULL;
}

// Pokémon Universe: the flags every region keeps its own of (docs/REGION_TEMPLATE.md): its
// 8 badges and "got a Pokémon", so a gym, obedience, HM use and the trainer card go by the
// region the player is in, and Elm gives a starter to a player who already has Pokémon.
static inline bool32 IsRegionCommonFlag(u16 id)
{
    return id == FLAG_SYS_POKEMON_GET || (id >= FLAG_BADGE01_GET && id <= FLAG_BADGE08_GET);
}
#endif

// Pokémon Universe: whether the player has got a Pokémon in any region (the start menu's
// POKéMON entry: the party goes with the player from region to region).
bool32 PlayerHasGotAPokemon(void)
{
    if (gSaveBlock1Ptr->flags[FLAG_SYS_POKEMON_GET / 8] & (1 << (FLAG_SYS_POKEMON_GET & 7)))
        return TRUE;
#if !IS_FRLG
    for (u32 region = REGION_NONE + 1; region < REGIONS_COUNT; region++)
    {
        if (RegionKeepsOwnStory(region)
         && GetRegionCommonSave(region)->systemFlags[(FLAG_SYS_POKEMON_GET - SYSTEM_FLAGS) / 8] & (1 << (FLAG_SYS_POKEMON_GET & 7)))
            return TRUE;
    }
#endif
    return FALSE;
}

u8 *GetFlagPointer(u16 id)
{
    if (id == 0)
        return NULL;
#if !IS_FRLG
    // Pokémon Universe: a region's block (docs/REGION_TEMPLATE.md). Blocks start on a byte
    // (asserted above), so FlagSet's id & 7 picks the right bit. A number in a block that the
    // region does not use has no storage.
    else if (id >= REGION_FLAGS_BASE)
        return GetRegionFlagPointer(id);
    else if (IsRegionCommonFlag(id) && RegionKeepsOwnStory(GetCurrentRegion()))
        return &GetRegionCommonSave(GetCurrentRegion())->systemFlags[(id - SYSTEM_FLAGS) / 8];
#endif
    else if (id < SPECIAL_FLAGS_START)
        return id < FLAGS_COUNT ? &gSaveBlock1Ptr->flags[id / 8] : NULL; // Pokémon Universe: NULL past Emerald's
#if TESTING
    else if (id >= TESTING_FLAGS_START)
        return &sTestFlags[(id - TESTING_FLAGS_START) / 8];
#endif // TESTING
    else if (id <= SPECIAL_FLAGS_END) // Pokémon Universe: NULL past the special flags
        return &sSpecialFlags[(id - SPECIAL_FLAGS_START) / 8];
    else
        return NULL;
}

u8 FlagSet(u16 id)
{
    u8 *ptr = GetFlagPointer(id);
    if (ptr)
        *ptr |= 1 << (id & 7);
    return 0;
}

u8 FlagToggle(u16 id)
{
    u8 *ptr = GetFlagPointer(id);
    if (ptr)
        *ptr ^= 1 << (id & 7);
    return 0;
}

u8 FlagClear(u16 id)
{
    u8 *ptr = GetFlagPointer(id);
    if (ptr)
        *ptr &= ~(1 << (id & 7));
    return 0;
}

bool8 FlagGet(u16 id)
{
    u8 *ptr = GetFlagPointer(id);

    if (!ptr)
        return FALSE;

    if (!(((*ptr) >> (id & 7)) & 1))
        return FALSE;

    return TRUE;
}
