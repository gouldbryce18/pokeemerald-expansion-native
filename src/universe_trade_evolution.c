// Pokémon Universe: the trade-evolution NPC (docs/plans/emerald-legacy.md, "Trade evolutions: the
// NPC"). The NPC "trades" a party Pokémon away and straight back so that it evolves; it stays the
// player's (its trainer, ID, nickname and moves are kept: only the species changes, as in a trade).
// Which Pokémon evolve, and into what, is expansion's own check (GetEvolutionTargetSpecies in
// EVO_MODE_TRADE), so held items (Metal Coat, Dragon Scale, ...) are used as in a real trade.
// Karrablast and Shelmet evolve only when traded for each other: the other one is looked for in the
// party, and then both evolve, one scene after the other.
//
// Script use (data/scripts/trade_evolution_npc.inc): special ChoosePartyMon puts the slot in
// VAR_0x8004; specialvar VAR_RESULT, TradeEvolutionNpc_Check answers (TRADE_EVO_NPC_*); then
// callnative Script_TradeEvolutionNpc_Evolve plays the scene(s) and continues the script.
#include "global.h"
#include "evolution_scene.h"
#include "event_data.h"
#include "item.h"
#include "main.h"
#include "overworld.h"
#include "pokemon.h"
#include "script.h"
#include "string_util.h"
#include "universe_trade_evolution.h"
#include "constants/party_menu.h"
#include "constants/pokemon.h"
#include "constants/universe.h"

// What the chosen Pokémon is waiting for (filled by the check, used by the evolve step)
static u8 sChosenSlot = PARTY_NOTHING_CHOSEN;
static u8 sPartnerSlot = PARTY_NOTHING_CHOSEN; // Karrablast/Shelmet: the other one, or none
static u16 sChosenTarget;
static u16 sPartnerTarget;

static enum Species TradeTarget(struct Pokemon *mon, struct Pokemon *partner)
{
    return GetEvolutionTargetSpecies(mon, EVO_MODE_TRADE, ITEM_NONE, partner, NULL, CHECK_EVO);
}

// Why a trade does not evolve it: a partner species (in gStringVar1) or a held item it lacks.
static u16 MissingCondition(enum Species species)
{
    const struct Evolution *evolutions = GetSpeciesEvolutions(species);
    if (evolutions == NULL)
        return TRADE_EVO_NPC_NO;
    for (u32 i = 0; evolutions[i].method != EVOLUTIONS_END; i++)
    {
        const struct EvolutionParam *params = evolutions[i].params;
        if (evolutions[i].method != EVO_TRADE || params == NULL)
            continue;
        for (u32 j = 0; params[j].condition != CONDITIONS_END; j++)
        {
            if (params[j].condition == IF_TRADE_PARTNER_SPECIES)
            {
                StringCopy(gStringVar1, GetSpeciesName(params[j].arg1));
                return TRADE_EVO_NPC_NEEDS_PARTNER;
            }
            if (params[j].condition == IF_HOLD_ITEM)
                return TRADE_EVO_NPC_NEEDS_ITEM;
        }
    }
    return TRADE_EVO_NPC_NO;
}

// specialvar: can the Pokémon in party slot VAR_0x8004 evolve by trading now?
u16 TradeEvolutionNpc_Check(void)
{
    u32 slot = gSpecialVar_0x8004;
    sChosenSlot = sPartnerSlot = PARTY_NOTHING_CHOSEN;
    if (slot >= gPartiesCount[B_TRAINER_PLAYER])
        return TRADE_EVO_NPC_NO;

    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][slot];
    if (GetMonData(mon, MON_DATA_IS_EGG))
        return TRADE_EVO_NPC_NO;
    StringCopy(gStringVar2, GetSpeciesName(GetMonData(mon, MON_DATA_SPECIES)));

    enum Species target = TradeTarget(mon, NULL);
    u32 partner = PARTY_NOTHING_CHOSEN;
    for (u32 i = 0; target == SPECIES_NONE && i < gPartiesCount[B_TRAINER_PLAYER]; i++)
    {
        if (i == slot || GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_IS_EGG))
            continue;
        target = TradeTarget(mon, &gParties[B_TRAINER_PLAYER][i]);
        if (target != SPECIES_NONE)
            partner = i;
    }
    if (target == SPECIES_NONE)
        return MissingCondition(GetMonData(mon, MON_DATA_SPECIES));

    sChosenSlot = slot;
    sChosenTarget = target;
    if (partner != PARTY_NOTHING_CHOSEN)
    {
        // The partner evolves too if trading with the chosen one evolves it (no Everstone)
        enum Species partnerTarget = TradeTarget(&gParties[B_TRAINER_PLAYER][partner], mon);
        if (partnerTarget != SPECIES_NONE)
        {
            sPartnerSlot = partner;
            sPartnerTarget = partnerTarget;
        }
    }
    return TRADE_EVO_NPC_EVOLVES;
}

static void CB2_TradeEvolutionNpc_Partner(void)
{
    u32 partner = sPartnerSlot;
    sPartnerSlot = PARTY_NOTHING_CHOSEN;
    gCB2_AfterEvolution = CB2_ReturnToFieldContinueScript;
    BeginEvolutionScene(&gParties[B_TRAINER_PLAYER][partner], sPartnerTarget, FALSE, partner);
}

// callnative: plays the evolution checked by TradeEvolutionNpc_Check, then continues the script.
void Script_TradeEvolutionNpc_Evolve(struct ScriptContext *ctx)
{
    if (sChosenSlot == PARTY_NOTHING_CHOSEN)
        return;
    ctx->waitAfterCallNative = TRUE;
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][sChosenSlot];
    struct Pokemon *partner = sPartnerSlot != PARTY_NOTHING_CHOSEN ? &gParties[B_TRAINER_PLAYER][sPartnerSlot] : NULL;

    // The trade's side effects (a held item used up), both before either species changes, as
    // in a real trade where both Pokémon are traded at once
    GetEvolutionTargetSpecies(mon, EVO_MODE_TRADE, ITEM_NONE, partner, NULL, DO_EVO);
    if (partner != NULL)
        GetEvolutionTargetSpecies(partner, EVO_MODE_TRADE, ITEM_NONE, mon, NULL, DO_EVO);

    gCB2_AfterEvolution = partner != NULL ? CB2_TradeEvolutionNpc_Partner : CB2_ReturnToFieldContinueScript;
    u32 slot = sChosenSlot;
    sChosenSlot = PARTY_NOTHING_CHOSEN;
    BeginEvolutionScene(mon, sChosenTarget, FALSE, slot);
    ScriptContext_Stop();
}
