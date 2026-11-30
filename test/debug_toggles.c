#include "global.h"
#include "event_data.h"
#include "overworld.h"
#include "test/test.h"

// Native only: the debug menu's last five entries of Flags & Vars (Collision OFF, Encounter OFF,
// Trainer See OFF, Catching OFF, Bag Use) work in the native build, which assigns the flags and
// the variable that expansion's config leaves at 0 (include/config/overworld.h,
// wild_encounter.h and battle.h; docs/DECISIONS.md, 2026-11-29). tests/smoke/debug_menu.replay
// plays each of them; here is what a replay cannot reach without losing a battle.
#if PLATFORM_NATIVE

// The four flags are special flags: no save holds them, and every start of the game clears
// them. A save flag here would put a cheat into the player's save file.
#define IS_SPECIAL_FLAG(flag) ((flag) >= SPECIAL_FLAGS_START && (flag) <= SPECIAL_FLAGS_END)
STATIC_ASSERT(IS_SPECIAL_FLAG(OW_FLAG_NO_COLLISION), NativeCollisionOffFlagMustBeASpecialFlag);
STATIC_ASSERT(IS_SPECIAL_FLAG(OW_FLAG_NO_TRAINER_SEE), NativeTrainerSeeOffFlagMustBeASpecialFlag);
STATIC_ASSERT(IS_SPECIAL_FLAG(WE_FLAG_NO_ENCOUNTER), NativeEncounterOffFlagMustBeASpecialFlag);
STATIC_ASSERT(IS_SPECIAL_FLAG(WE_FLAG_NO_CATCHING), NativeCatchingOffFlagMustBeASpecialFlag);
// Bag Use is a save variable: the debug menu's entry takes no other kind (src/debug.c).
STATIC_ASSERT(B_VAR_NO_BAG_USE >= VARS_START && B_VAR_NO_BAG_USE <= VARS_END, NativeBagUseVarMustBeASaveVar);

// src/overworld.c; no header declares it.
void Overworld_ResetBattleFlagsAndVars(void);

TEST("A whiteout switches the debug menu's Catching OFF and Bag Use off, and leaves its other three on")
{
    FlagSet(OW_FLAG_NO_COLLISION);
    FlagSet(OW_FLAG_NO_TRAINER_SEE);
    FlagSet(WE_FLAG_NO_ENCOUNTER);
    FlagSet(WE_FLAG_NO_CATCHING);
    VarSet(B_VAR_NO_BAG_USE, NO_BAG_IN_BATTLE);

    Overworld_ResetBattleFlagsAndVars();

    EXPECT(!FlagGet(WE_FLAG_NO_CATCHING));
    EXPECT_EQ(VarGet(B_VAR_NO_BAG_USE), NO_BAG_RESTRICTION);
    EXPECT(FlagGet(OW_FLAG_NO_COLLISION));
    EXPECT(FlagGet(OW_FLAG_NO_TRAINER_SEE));
    EXPECT(FlagGet(WE_FLAG_NO_ENCOUNTER));

    // The runner does not reset flags between tests.
    FlagClear(OW_FLAG_NO_COLLISION);
    FlagClear(OW_FLAG_NO_TRAINER_SEE);
    FlagClear(WE_FLAG_NO_ENCOUNTER);
}

#endif // PLATFORM_NATIVE
