// Pokémon Universe: what Johto's imported scripts call that expansion lacks. Adapted from
// smithk200's Gold-And-Silver-Gen-3-Decomp (Heart & Soul on expansion; used with the
// owner's permission, docs/DECISIONS.md "Johto from Heart & Soul").
#include "global.h"
#include "johto.h"
#include "naming_screen.h"
#include "overworld.h"
#include "region_save.h"
#include "string_util.h"
#include "constants/characters.h"
#include "constants/pokemon.h"
#include "item.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "script.h"
#include "event_data.h"

static const u8 sText_DefaultJohtoRival[] = _("SILVER");

const u8 *GetJohtoRivalName(void)
{
    if (gJohtoSave.rivalName[0] == EOS)
        return sText_DefaultJohtoRival;
    return gJohtoSave.rivalName;
}

// special NameRival: Elm's lab, when the police officer asks the thief's name.
// The port named him in SaveBlock2; here he has his own name in Johto's save space.
void NameRival(void)
{
    StringCopy(gJohtoSave.rivalName, sText_DefaultJohtoRival);
    DoNamingScreen(NAMING_SCREEN_RIVAL, gJohtoSave.rivalName, 0, 0, 0, CB2_ReturnToFieldContinueScript);
}

// callnative SetTimeBasedEncounters (the port's SetTimeEncounters, on resuming a map): the
// port picks day or night wild Pokémon with it. Ours come from expansion's time-of-day
// encounters instead, not on yet (OW_TIME_OF_DAY_ENCOUNTERS), so there is nothing to do.
void SetTimeBasedEncounters(void)
{
}

// removenamedmon GIFT (asm/macros/event.inc): a Johto errand takes a Pokémon of the
// player's back by its nickname. GIFT 1: KENYA, which must hold mail (Route 31's sleepy
// man); GIFT 2: SHUCKIE (Cianwood), kept when its friendship is over 200. VAR_RESULT:
// MON_GIVEN_TO_PARTY when it is taken, 3 when Shuckie is kept, else MON_CANT_GIVE (not in
// the party, or the player's only Pokémon).
// The port's ScrCmd_removenamedmon looked at the first slot only; this looks at each.
#define NAMED_MON_KEPT 3

void RemoveNamedMon(struct ScriptContext *ctx)
{
    static const u8 sKenya[] = _("KENYA");
    static const u8 sShuckie[] = _("SHUCKIE");
    u16 giftId = ScriptReadHalfword(ctx);
    const u8 *target;
    u8 nickname[POKEMON_NAME_LENGTH + 1];
    u32 i;

    gSpecialVar_Result = MON_CANT_GIVE;
    if (giftId == 1)
        target = sKenya;
    else if (giftId == 2)
        target = sShuckie;
    else
        return;

    if (CalculatePlayerPartyCount() <= 1)
        return;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gPlayerParty[i];

        if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
            continue;
        GetMonData(mon, MON_DATA_NICKNAME, nickname);
        if (StringCompare(nickname, target) != 0)
            continue;

        if (giftId == 1 && !ItemIsMail(GetMonData(mon, MON_DATA_HELD_ITEM)))
            return;
        if (giftId == 2 && GetMonData(mon, MON_DATA_FRIENDSHIP) > 200)
        {
            gSpecialVar_Result = NAMED_MON_KEPT;
            return;
        }
        ZeroMonData(mon);
        CompactPartySlots();
        CalculatePlayerPartyCount();
        gSpecialVar_Result = MON_GIVEN_TO_PARTY;
        return;
    }
}

// specials CheckHooh, CheckAerodactyl, CheckKabuto, CheckOmanyte: Ruins of Alph's wall chambers
// open when the lead Pokémon is the one pictured (as the port's braille_puzzles.c does it).
static bool8 LeadMonIs(enum Species species)
{
    return GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES_OR_EGG) == species;
}

bool8 CheckHooh(void)       { return LeadMonIs(SPECIES_HO_OH); }
bool8 CheckAerodactyl(void) { return LeadMonIs(SPECIES_AERODACTYL); }
bool8 CheckKabuto(void)     { return LeadMonIs(SPECIES_KABUTO); }
bool8 CheckOmanyte(void)    { return LeadMonIs(SPECIES_OMANYTE); }
