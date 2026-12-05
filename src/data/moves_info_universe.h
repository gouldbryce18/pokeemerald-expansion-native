// Pokémon Universe: our changes to expansion's moves, included at the end of gMovesInfo
// (src/data/moves_info.h) in the game, not in expansion's tests. Each line sets one field of an
// entry above again and leaves the rest as expansion has it, so moves_info.h itself stays
// expansion's. docs/GAME_CHANGES.md lists what each change is for.

// A move's whole list of additional effects (the list and its count, as ADDITIONAL_EFFECTS does).
#define UNIVERSE_EFFECTS(move, ...) \
    [move].additionalEffects = EFFECTS_ARR(__VA_ARGS__), \
    [move].numAdditionalEffects = ARRAY_COUNT(EFFECTS_ARR(__VA_ARGS__))

// ---- Emerald Legacy (docs/plans/emerald-legacy.md) ------------------------------------------
// Power, accuracy, PP and type: generated from tools/universe/legacy_moves.csv.
#include "moves_info_legacy.h"

// Effects, from Legacy's move table (its site's Move Changes). expansion's value in each comment.
UNIVERSE_EFFECTS(MOVE_CONSTRICT, { // 10% Speed drop
    .moveEffect = MOVE_EFFECT_STAT_MINUS,
    .speed = 1,
    .chance = 30,
}),
UNIVERSE_EFFECTS(MOVE_IRON_TAIL, { // 30% Defense drop
    .moveEffect = MOVE_EFFECT_STAT_MINUS,
    .defense = 1,
    .chance = 20,
}),
UNIVERSE_EFFECTS(MOVE_METAL_CLAW, { // 10% Attack raise
    .moveEffect = MOVE_EFFECT_STAT_PLUS,
    .attack = 1,
    .self = TRUE,
    .chance = 20,
}),
UNIVERSE_EFFECTS(MOVE_ROCK_SMASH, { // 50% Defense drop
    .moveEffect = MOVE_EFFECT_STAT_MINUS,
    .defense = 1,
    .chance = 20,
}),
UNIVERSE_EFFECTS(MOVE_WATERFALL, { // 20% flinch
    .moveEffect = MOVE_EFFECT_FLINCH,
    .chance = 30,
}),
UNIVERSE_EFFECTS(MOVE_MUDDY_WATER, { // 30% accuracy drop
    .moveEffect = MOVE_EFFECT_STAT_MINUS,
    .speed = 1,
    .chance = 50,
}),
[MOVE_MUDDY_WATER].description = COMPOUND_STRING(
    "Attacks with muddy water.\n"
    "May lower Speed."),
UNIVERSE_EFFECTS(MOVE_BLAZE_KICK, { // 10% burn
    .moveEffect = MOVE_EFFECT_BURN,
    .chance = 20,
}, {
    .moveEffect = MOVE_EFFECT_FLINCH,
    .chance = 20,
}),
[MOVE_BLAZE_KICK].description = COMPOUND_STRING(
    "High critical-hit ratio.\n"
    "May burn or cause flinching."),
UNIVERSE_EFFECTS(MOVE_VISE_GRIP, { // none
    .moveEffect = MOVE_EFFECT_STAT_MINUS,
    .attack = 1,
    .chance = 20,
}),
[MOVE_VISE_GRIP].description = COMPOUND_STRING(
    "Grips the foe with large\n"
    "pincers. May lower Attack."),
UNIVERSE_EFFECTS(MOVE_HYPER_VOICE, { // none
    .moveEffect = MOVE_EFFECT_CONFUSION,
    .chance = 30,
}),
[MOVE_HYPER_VOICE].description = COMPOUND_STRING(
    "A loud sound-wave attack.\n"
    "May confuse the foe."),
// "50% chance to boost crit chance": expansion's crit raise also raises a doubles partner's
UNIVERSE_EFFECTS(MOVE_LEAF_BLADE, { // none
    .moveEffect = MOVE_EFFECT_CRIT_PLUS_SIDE,
    .self = TRUE,
    .chance = 50,
}),
[MOVE_LEAF_BLADE].description = COMPOUND_STRING(
    "High critical-hit ratio. May\n"
    "raise the user's crit ratio."),
[MOVE_CUT].criticalHitStage = 1, // 0; Bug type from legacy_moves.csv
[MOVE_CUT].description = COMPOUND_STRING(
    "Cuts with sharp scythes.\n"
    "High critical-hit ratio."),
// Sky Attack and Razor Wind no longer charge for a turn (Sleep Talk and Instruct may use them)
[MOVE_SKY_ATTACK].effect = EFFECT_HIT, // EFFECT_TWO_TURNS_ATTACK
[MOVE_SKY_ATTACK].sleepTalkBanned = FALSE,
[MOVE_SKY_ATTACK].instructBanned = FALSE,
[MOVE_SKY_ATTACK].description = COMPOUND_STRING(
    "May flinch the foe and has\n"
    "a high critical-hit ratio."),
[MOVE_RAZOR_WIND].effect = EFFECT_HIT, // EFFECT_TWO_TURNS_ATTACK; Flying from legacy_moves.csv
[MOVE_RAZOR_WIND].sleepTalkBanned = FALSE,
[MOVE_RAZOR_WIND].instructBanned = FALSE,
UNIVERSE_EFFECTS(MOVE_RAZOR_WIND, { // none: traps for 2-5 turns
    .moveEffect = MOVE_EFFECT_WRAP,
    .argument.wrapped = B_MSG_WRAPPED_WHIRLPOOL,
}),
[MOVE_RAZOR_WIND].description = COMPOUND_STRING(
    "Whips up a whirlwind that\n"
    "traps the foe for 2-5 turns."),
// Spit Up and Swallow leave Stockpile's defenses (B_STOCKPILE_KEEPS_DEFS)
[MOVE_STOCKPILE].description = COMPOUND_STRING(
    "Raises defenses; they stay\n"
    "after Spit Up or Swallow."),

#undef UNIVERSE_EFFECTS
