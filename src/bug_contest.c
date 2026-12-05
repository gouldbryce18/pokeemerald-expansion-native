// Pokémon Universe: National Park's Bug-Catching Contest, after smithk200's Gen 2 port
// (src/bug_contest.c and ScrCmd_remove5mons there), with these changes:
//  - The Pokémon in slots 2-6 go into gJohtoSave.bugContestHeldMons while the player is in the
//    contest. The port relied on the saved party (SavePlayerParty), which saving during the contest
//    overwrote, losing those Pokémon; and nothing ended the contest on a white-out.
//  - The lead's identity is kept in the save, so the player can't hand in their own lead as the
//    catch (the port's check never got the lead's identity).
//  - Ending the contest always rebuilds the party as: the lead, then the held Pokémon. The other
//    bugs caught are released (only the chosen one is kept, sent to the PC), as in HG/SS.
#include "global.h"
#include "bug_contest.h"
#include "event_data.h"
#include "item.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "region_save.h"
#include "script.h"
#include "string_util.h"
#include "constants/items.h"
#include "constants/map_event_ids.h"
#include "constants/party_menu.h"
#include "constants/species.h"

void BugContestHoldParty(struct ScriptContext *ctx)
{
    u32 i, held = 0;

    (void)ctx;
    if (GetMonData(&gPlayerParty[0], MON_DATA_HP) == 0
     || GetMonData(&gPlayerParty[0], MON_DATA_SPECIES_OR_EGG) == SPECIES_EGG)
    {
        gSpecialVar_Result = MON_CANT_GIVE;
        return;
    }
    for (i = 0; i < ARRAY_COUNT(gJohtoSave.bugContestHeldMons); i++)
        ZeroMonData(&gJohtoSave.bugContestHeldMons[i]);
    for (i = 1; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) != SPECIES_NONE)
        {
            gJohtoSave.bugContestHeldMons[held++] = gPlayerParty[i];
            ZeroMonData(&gPlayerParty[i]);
        }
    }
    CalculatePlayerPartyCount();
    gSpecialVar_Result = MON_GIVEN_TO_PARTY;
}

void EnterBugContestMode(void)
{
    FlagSetIn(REGION_JOHTO, FLAG_SYS_BUG_CONTEST_MODE);
    gJohtoSave.bugContestLeadPersonality = GetMonData(&gPlayerParty[0], MON_DATA_PERSONALITY);
    gJohtoSave.bugContestLeadOtId = GetMonData(&gPlayerParty[0], MON_DATA_OT_ID);
}

void ExitBugContestMode(void)
{
    struct Pokemon lead;
    u32 i, n = 1;

    if (!FlagGetIn(REGION_JOHTO, FLAG_SYS_BUG_CONTEST_MODE))
        return;
    FlagClearIn(REGION_JOHTO, FLAG_SYS_BUG_CONTEST_MODE);
    lead = gPlayerParty[0];
    ZeroPlayerPartyMons();
    gPlayerParty[0] = lead;
    for (i = 0; i < ARRAY_COUNT(gJohtoSave.bugContestHeldMons); i++)
    {
        if (GetMonData(&gJohtoSave.bugContestHeldMons[i], MON_DATA_SPECIES) != SPECIES_NONE)
            gPlayerParty[n++] = gJohtoSave.bugContestHeldMons[i];
        ZeroMonData(&gJohtoSave.bugContestHeldMons[i]);
    }
    CalculatePlayerPartyCount();
    gJohtoSave.bugContestLeadPersonality = 0;
    gJohtoSave.bugContestLeadOtId = 0;
}

// Called by DoWhiteOut: the contest ends and the held Pokémon come back.
void BugContest_OnWhiteOut(void)
{
    if (!FlagGetIn(REGION_JOHTO, FLAG_SYS_BUG_CONTEST_MODE))
        return;
    ExitBugContestMode();
    RemoveSafariBalls();
    VarSetIn(REGION_JOHTO, VAR_BUG_CONTEST_STATE, 0);
}

bool8 TransferBugContestMon(void)
{
    struct Pokemon *mon = &gPlayerParty[VarGet(VAR_0x8004)];

    if (CopyMonToPC(mon) != MON_CANT_GIVE)
    {
        ZeroMonData(mon);
        CompactPartySlots();
        CalculatePlayerPartyCount();
        gSpecialVar_Result = MON_GIVEN_TO_PC;
    }
    else
    {
        gSpecialVar_Result = MON_CANT_GIVE;
    }
    return FALSE;
}

// The port's judging: by the catch's max HP, with some luck near the edges.
bool8 JudgeBugContestMon(void)
{
    static const u16 sFirstPlaceRewards[]  = {ITEM_MOON_STONE, ITEM_SUN_STONE, ITEM_LEAF_STONE};
    static const u16 sSecondPlaceRewards[] = {ITEM_FIRE_STONE, ITEM_THUNDER_STONE, ITEM_WATER_STONE};
    static const u16 sThirdPlaceRewards[]  = {
        ITEM_ORAN_BERRY, ITEM_CHERI_BERRY, ITEM_PERSIM_BERRY,
        ITEM_PECHA_BERRY, ITEM_RAWST_BERRY, ITEM_ASPEAR_BERRY, ITEM_CHESTO_BERRY
    };
    u32 maxHP = GetMonData(&gPlayerParty[VarGet(VAR_0x8004)], MON_DATA_MAX_HP);
    u32 rand = Random() % 100;

    if (maxHP < 41)
        gSpecialVar_Result = 3;
    else if (maxHP <= 46)
        gSpecialVar_Result = (rand < 50) ? 2 : 3;
    else if (maxHP <= 47)
        gSpecialVar_Result = (rand < 75) ? 1 : 2;
    else
        gSpecialVar_Result = 1;

    switch (gSpecialVar_Result)
    {
    case 1:
        VarSet(VAR_0x8005, sFirstPlaceRewards[Random() % ARRAY_COUNT(sFirstPlaceRewards)]);
        break;
    case 2:
        VarSet(VAR_0x8005, sSecondPlaceRewards[Random() % ARRAY_COUNT(sSecondPlaceRewards)]);
        break;
    default:
        VarSet(VAR_0x8005, sThirdPlaceRewards[Random() % ARRAY_COUNT(sThirdPlaceRewards)]);
        break;
    }
    return FALSE;
}

bool8 RemoveSafariBalls(void)
{
    u16 count = CountTotalItemQuantityInBag(ITEM_SAFARI_BALL);

    if (count > 0)
        RemoveBagItem(ITEM_SAFARI_BALL, count);
    return FALSE;
}

bool8 ShowBugContestChosenMon(void)
{
    enum Species species = GetMonData(&gPlayerParty[VarGet(VAR_0x8004)], MON_DATA_SPECIES);

    StringCopy(gStringVar1, GetSpeciesName(species));
    switch (species)
    {
    case SPECIES_WEEDLE:     gSpecialVar_Result = LOCALID_BUGCONTEST_WEEDLE; break;
    case SPECIES_METAPOD:    gSpecialVar_Result = LOCALID_BUGCONTEST_METAPOD; break;
    case SPECIES_KAKUNA:     gSpecialVar_Result = LOCALID_BUGCONTEST_KAKUNA; break;
    case SPECIES_SEWADDLE:   gSpecialVar_Result = LOCALID_BUGCONTEST_SEWADDLE; break;
    case SPECIES_VENIPEDE:   gSpecialVar_Result = LOCALID_BUGCONTEST_VENIPEDE; break;
    case SPECIES_BUTTERFREE: gSpecialVar_Result = LOCALID_BUGCONTEST_BUTTERFREE; break;
    case SPECIES_BEEDRILL:   gSpecialVar_Result = LOCALID_BUGCONTEST_BEEDRILL; break;
    case SPECIES_SCYTHER:    gSpecialVar_Result = LOCALID_BUGCONTEST_SCYTHER; break;
    case SPECIES_PINSIR:     gSpecialVar_Result = LOCALID_BUGCONTEST_PINSIR; break;
    default:                 gSpecialVar_Result = LOCALID_BUGCONTEST_CATERPIE; break;
    }
    return FALSE;
}

// TRUE when the chosen Pokémon may be judged: one chosen, and not the player's own lead.
bool8 ValidateBugContestSelectedMon(void)
{
    u32 monIndex = VarGet(VAR_0x8004);

    if (monIndex == PARTY_NOTHING_CHOSEN || monIndex >= PARTY_SIZE
     || GetMonData(&gPlayerParty[monIndex], MON_DATA_SPECIES) == SPECIES_NONE)
    {
        gSpecialVar_Result = FALSE;
        return FALSE;
    }
    gSpecialVar_Result = !(GetMonData(&gPlayerParty[monIndex], MON_DATA_PERSONALITY) == gJohtoSave.bugContestLeadPersonality
                        && GetMonData(&gPlayerParty[monIndex], MON_DATA_OT_ID) == gJohtoSave.bugContestLeadOtId);
    return FALSE;
}
