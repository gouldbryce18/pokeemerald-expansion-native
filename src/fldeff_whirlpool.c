// Pokémon Universe: Whirlpool used from the party menu, while facing a whirlpool at sea
// (OBJ_EVENT_GFX_WHIRLPOOL). Walking into one runs EventScript_Whirlpool instead
// (data/scripts/gs_common.inc). After Rock Smash (fldeff_rocksmash.c).
#include "global.h"
#include "event_data.h"
#include "field_effect.h"
#include "fldeff.h"
#include "party_menu.h"
#include "script.h"
#include "constants/event_objects.h"

extern const u8 EventScript_UseWhirlpool[];

static void FieldCallback_Whirlpool(void)
{
    gSpecialVar_Result = GetCursorSelectionMonId();
    ScriptContext_SetupScript(EventScript_UseWhirlpool);
}

bool32 SetUpFieldMove_Whirlpool(void)
{
    if (CheckObjectGraphicsInFrontOfPlayer(OBJ_EVENT_GFX_WHIRLPOOL) != TRUE)
        return FALSE;
    gFieldCallback2 = FieldCallback_PrepareFadeInFromMenu;
    gPostMenuFieldCallback = FieldCallback_Whirlpool;
    return TRUE;
}
