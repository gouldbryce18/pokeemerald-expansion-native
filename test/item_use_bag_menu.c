#include "global.h"
#include "battle.h"
#include "item_use.h"
#include "party_menu.h"
#include "constants/items.h"
#include "test/test.h"

// Native only: an item used from the bag menu in battle (a Poke Ball; an X item or a Dire Hit
// in a single battle) is checked with no Pokemon: ItemUseInBattle_BagMenu passes NULL to
// CannotUseItemsInBattle, which reads its HP first. The GBA reads its BIOS there, which is
// never 0; the native build stopped with a segmentation fault at both widths, at every ball
// thrown from the bag, until 2026-11-29 (src/item_use.c; docs/DECISIONS.md). The replay
// tests/smoke/debug_menu.replay throws the ball; this pins what the HP is taken to be: not 0,
// or the item would be refused as for a fainted Pokemon.
#if PLATFORM_NATIVE

TEST("CannotUseItemsInBattle allows a Dire Hit from the bag menu, which passes no Pokemon")
{
    struct BattlePokemon saved = gBattleMons[B_POSITION_PLAYER_LEFT];
    u8 savedSlot = gPartyMenu.slotId;

    ASSUME(GetItemBattleUsage(ITEM_DIRE_HIT) == EFFECT_ITEM_SET_FOCUS_ENERGY);
    memset(&gBattleMons[B_POSITION_PLAYER_LEFT], 0, sizeof(gBattleMons[B_POSITION_PLAYER_LEFT]));
    gPartyMenu.slotId = 0;

    EXPECT(!CannotUseItemsInBattle(ITEM_DIRE_HIT, NULL));

    gBattleMons[B_POSITION_PLAYER_LEFT] = saved;
    gPartyMenu.slotId = savedSlot;
}

#endif // PLATFORM_NATIVE
