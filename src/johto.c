// Pokémon Universe: what Johto's imported scripts call that expansion lacks. Adapted from
// smithk200's Gold-And-Silver-Gen-3-Decomp (Heart & Soul on expansion; used with the
// owner's permission, docs/UNIVERSE_DECISIONS.md "Johto from Heart & Soul").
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
#include "event_object_movement.h"
#include "pokemon_storage_system.h"
#include "script.h"
#include "event_data.h"
#include "mail.h"
#include "move.h"
#include "pokedex.h"
#include "random.h"
#include "strings.h"
#include "constants/daycare.h"
#include "constants/easy_chat.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/pokeball.h"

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

// givenamedmon GIFT (asm/macros/event.inc): a Johto gift Pokémon with its own nickname or
// trainer. 1 KENYA (Spearow, holding Kenya's mail; party only, as it must be carried),
// 2 SHUCKIE (Shuckle), 3 Bill's Eevee, 4 the Dragon's Den Dratini (Extreme Speed), 5 Wattson's
// Voltorb. VAR_RESULT: MON_GIVEN_TO_PARTY, MON_GIVEN_TO_PC or MON_CANT_GIVE.
// The port's ScrCmd_givenamedmon only ever used an empty party slot and always wrote mail slot 0.
struct NamedGift
{
    enum Species species;
    u8 level;
    enum Item item;
    const u8 *nickname;   // NULL: the species name
    const u8 *otName;     // NULL: the player
    u32 otId;             // the player's when otName is NULL
};

static const u8 sKenyaNickname[] = _("KENYA");
static const u8 sKenyaOtName[] = _("RUDY");
static const u8 sShuckieNickname[] = _("SHUCKIE");
static const u8 sShuckieOtName[] = _("KIRK");
static const u8 sBillOtName[] = _("BILL");
static const u8 sWattsonOtName[] = _("WATTSON");

static const struct NamedGift sNamedGifts[] =
{
    [1] = {SPECIES_SPEAROW, 20, ITEM_RETRO_MAIL, sKenyaNickname, sKenyaOtName, 61225},
    [2] = {SPECIES_SHUCKLE, 20, ITEM_BERRY_JUICE, sShuckieNickname, sShuckieOtName, 4336},
    [3] = {SPECIES_EEVEE, 20, ITEM_NONE, NULL, sBillOtName, 5231},
    [4] = {SPECIES_DRATINI, 15, ITEM_NONE, NULL, NULL, 0},
    [5] = {SPECIES_VOLTORB, 35, ITEM_NONE, NULL, sWattsonOtName, 55346},
};

static const u16 sKenyaMailWords[MAIL_WORDS_COUNT] =
{
    EC_WORD_YUP, EC_WORD_MAIL, EC_WORD_TIME, EC_WORD_TAKE, EC_WORD_THIS,
    EC_WORD_POKEMON, EC_WORD_DON_T, EC_WORD_LOSE, EC_WORD_IT,
};

void GiveNamedMon(struct ScriptContext *ctx)
{
    u16 giftId = ScriptReadHalfword(ctx);
    const struct NamedGift *gift;
    struct Pokemon mon;

    gSpecialVar_Result = MON_CANT_GIVE;
    if (giftId == 0 || giftId >= ARRAY_COUNT(sNamedGifts))
        return;
    gift = &sNamedGifts[giftId];
    if (gift->item != ITEM_NONE && ItemIsMail(gift->item) && CalculatePlayerPartyCount() >= PARTY_SIZE)
        return;

    if (gift->otName != NULL)
        CreateMon(&mon, gift->species, gift->level, Random32(), OTID_STRUCT_PRESET(gift->otId));
    else
        CreateMon(&mon, gift->species, gift->level, Random32(), OTID_STRUCT_PLAYER_ID);
    if (gift->nickname != NULL)
        SetMonData(&mon, MON_DATA_NICKNAME, gift->nickname);
    if (gift->otName != NULL)
        SetMonData(&mon, MON_DATA_OT_NAME, gift->otName);
    if (gift->item != ITEM_NONE && ItemIsMail(gift->item))
    {
        u8 mailId = GiveMailToMonByItemId(&mon, gift->item);
        if (mailId != MAIL_NONE)
        {
            struct Mail *mail = &gSaveBlock1Ptr->mail[mailId];
            memcpy(mail->words, sKenyaMailWords, sizeof(sKenyaMailWords));
            StringCopy(mail->playerName, gift->otName);
            mail->trainerId[0] = gift->otId;
            mail->trainerId[1] = gift->otId >> 8;
            mail->trainerId[2] = gift->otId >> 16;
            mail->trainerId[3] = gift->otId >> 24;
        }
    }
    else if (gift->item != ITEM_NONE)
    {
        enum Item item = gift->item;
        SetMonData(&mon, MON_DATA_HELD_ITEM, &item);
    }
    if (giftId == 4)
    {
        enum Move move = MOVE_EXTREME_SPEED;
        u8 pp = GetMovePP(move);
        SetMonData(&mon, MON_DATA_MOVE1, &move);
        SetMonData(&mon, MON_DATA_PP1, &pp);
    }
    CalculateMonStats(&mon);
    gSpecialVar_Result = GiveCapturedMonToPlayer(&mon);
    if (gSpecialVar_Result != MON_CANT_GIVE)
    {
        HandleSetPokedexFlagFromMon(&mon, FLAG_SET_SEEN);
        HandleSetPokedexFlagFromMon(&mon, FLAG_SET_CAUGHT);
    }
}

// giveoddegg N (asm/macros/event.inc): the Route 34 Day-Care's Odd Egg, N 1-7: Pichu, Cleffa,
// Igglybuff, Tyrogue, Smoochum, Elekid, Magby (the script picks N at random). A 14% chance to be
// shiny, as in Heart & Soul; it hatches after 2 egg cycles. VAR_RESULT as givemon's.
// (The port also made it always shiny for a list of its testers' names; that is left out.)
void GiveOddEgg(struct ScriptContext *ctx)
{
    static const enum Species sOddEggSpecies[] =
    {
        SPECIES_NONE, SPECIES_PICHU, SPECIES_CLEFFA, SPECIES_IGGLYBUFF, SPECIES_TYROGUE,
        SPECIES_SMOOCHUM, SPECIES_ELEKID, SPECIES_MAGBY,
    };
    u16 which = VarGet(ScriptReadHalfword(ctx));
    struct Pokemon mon;
    enum Species species;
    bool32 shiny, isEgg = TRUE;
    u8 metLevel = 0, cycles;
    enum PokeBall ball = BALL_POKE;

    gSpecialVar_Result = MON_CANT_GIVE;
    if (which == 0 || which >= ARRAY_COUNT(sOddEggSpecies))
        return;
    species = sOddEggSpecies[which];
    CreateMon(&mon, species, EGG_HATCH_LEVEL, Random32(), OTID_STRUCT_PLAYER_ID);
    shiny = (Random() % 100) < 14;
    cycles = min(gSpeciesInfo[species].eggCycles, 2);
    SetMonData(&mon, MON_DATA_IS_SHINY, &shiny);
    SetMonData(&mon, MON_DATA_POKEBALL, &ball);
    SetMonData(&mon, MON_DATA_NICKNAME, gText_EggNickname);
    SetMonData(&mon, MON_DATA_MET_LEVEL, &metLevel);
    SetMonData(&mon, MON_DATA_IS_EGG, &isEgg);
    SetMonData(&mon, MON_DATA_FRIENDSHIP, &cycles);   // an egg's friendship is its cycles left
    gSpecialVar_Result = GiveCapturedMonToPlayer(&mon);
}

// specials HaircutBrother1, HaircutBrother2: Goldenrod Underground's haircut raises the
// friendship of party slot VAR_0x8004. The amounts are ours (the older brother 3, the younger
// 5); the port named two friendship events but gave them no values.
static void Haircut(u32 amount)
{
    struct Pokemon *mon = &gPlayerParty[gSpecialVar_0x8004];
    u32 friendship = GetMonData(mon, MON_DATA_FRIENDSHIP) + amount;

    if (gSpecialVar_0x8004 >= PARTY_SIZE)
        return;
    if (friendship > MAX_FRIENDSHIP)
        friendship = MAX_FRIENDSHIP;
    SetMonData(mon, MON_DATA_FRIENDSHIP, &friendship);
}

void HaircutBrother1(void) { Haircut(3); }
void HaircutBrother2(void) { Haircut(5); }

// removegenericmon SPECIES: takes the party Pokémon the player chose (VAR_0x8004) if it is that
// species. VAR_RESULT: FALSE (none chosen, or another species; nothing taken), else
// MON_SATISFACTORY (a level 100 Magikarp, the port's rule) or MON_UNSATISFACTORY. Ours: the port's
// took party slot 1 whichever Pokémon was chosen.
void RemoveGenericMon(struct ScriptContext *ctx)
{
    u16 targetSpecies = ScriptReadHalfword(ctx);
    u32 monIndex = VarGet(VAR_0x8004);
    struct Pokemon *mon;

    if (monIndex >= PARTY_SIZE)
    {
        gSpecialVar_Result = FALSE;
        return;
    }
    mon = &gPlayerParty[monIndex];
    if (GetMonData(mon, MON_DATA_SPECIES_OR_EGG) != targetSpecies)
    {
        gSpecialVar_Result = FALSE;
        return;
    }
    if (targetSpecies == SPECIES_MAGIKARP && GetMonData(mon, MON_DATA_LEVEL) == MAX_LEVEL)
        gSpecialVar_Result = MON_SATISFACTORY;
    else
        gSpecialVar_Result = MON_UNSATISFACTORY;
    ZeroMonData(mon);
    CompactPartySlots();
    CalculatePlayerPartyCount();
}

// Tohjo Falls' Giovanni room (HG/SS's Celebi event): the scene plays only when the lead Pokemon
// is Celebi, at full HP, and visible as the follower. As the port wrote it (it read the party
// through gParties[B_TRAINER_PLAYER], our gPlayerParty).
bool8 CheckCelebi(void)
{
    struct Pokemon *mon = &gPlayerParty[0];
    struct ObjectEvent *follower;

    if (GetMonData(mon, MON_DATA_SPECIES_OR_EGG) != SPECIES_CELEBI)
        return FALSE;
    if (GetMonData(mon, MON_DATA_HP) != GetMonData(mon, MON_DATA_MAX_HP))
        return FALSE;
    follower = GetFollowerObject();
    if (follower == NULL || follower->invisible)
        return FALSE;
    return TRUE;
}

// Baoba's Safari Zone challenges (baobacheckmon N): is the Pokemon the player chose (VAR_0x8004)
// one of challenge N's species? The species lists are the port's. The port's own version read
// party slot 0 whatever was chosen, and read N as one byte where the macro writes two.
void BaobaCheckMon(struct ScriptContext *ctx)
{
    static const u16 sChallenge1[] = {SPECIES_CACNEA, SPECIES_LOTAD, SPECIES_MAKUHITA, SPECIES_LOMBRE,
                                      SPECIES_TRAPINCH, SPECIES_BELDUM, SPECIES_VIBRAVA, SPECIES_NONE};
    static const u16 sChallenge2[] = {SPECIES_TROPIUS, SPECIES_CHIMECHO, SPECIES_ABSOL, SPECIES_CASTFORM,
                                      SPECIES_NONE};
    static const u16 sChallenge3[] = {SPECIES_BARBOACH, SPECIES_WHISCASH, SPECIES_MEDITITE, SPECIES_NUMEL,
                                      SPECIES_BALTOY, SPECIES_ABSOL, SPECIES_MEDICHAM, SPECIES_CAMERUPT,
                                      SPECIES_NONE};
    static const u16 sChallenge4[] = {SPECIES_WHISMUR, SPECIES_NOSEPASS, SPECIES_BAGON, SPECIES_RELICANTH,
                                      SPECIES_FEEBAS, SPECIES_NONE};
    static const u16 *const sChallenges[] = {sChallenge1, sChallenge2, sChallenge3, sChallenge4};
    u16 challenge = ScriptReadHalfword(ctx);
    u16 slot = VarGet(VAR_0x8004);
    const u16 *list;
    u16 species;

    gSpecialVar_Result = FALSE;
    if (challenge < 1 || challenge > ARRAY_COUNT(sChallenges) || slot >= PARTY_SIZE)
        return;
    if (GetMonData(&gPlayerParty[slot], MON_DATA_IS_EGG))
        return;
    species = GetMonData(&gPlayerParty[slot], MON_DATA_SPECIES);
    if (species == SPECIES_NONE)
        return;
    for (list = sChallenges[challenge - 1]; *list != SPECIES_NONE; list++)
    {
        if (*list == species)
        {
            gSpecialVar_Result = TRUE;
            return;
        }
    }
}
