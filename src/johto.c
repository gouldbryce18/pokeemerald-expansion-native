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
