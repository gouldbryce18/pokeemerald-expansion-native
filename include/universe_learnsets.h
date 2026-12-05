#ifndef GUARD_UNIVERSE_LEARNSETS_H
#define GUARD_UNIVERSE_LEARNSETS_H

// Pokémon Universe: learnsets that grow region by region (docs/plans/emerald-legacy.md). Each
// region has a generation (Kanto 1, Johto 2, Hoenn 3, ... Paldea 9); a region the player has
// been in unlocks its generation. The player's Pokémon learn by level-up from every unlocked
// generation's list merged, and a TM teaches a move only if a game of an unlocked generation
// let the species learn it. Wild and trainers' Pokémon keep expansion's lists (Gen 9).

#include "global.h"
#include "pokemon.h"

// A TM/HM move and the generations (bit g: generation g) whose games let a species learn it
// (src/data/pokemon/teachable_generations.h, made by tools/universe/gen_learnset_data.py)
struct TeachableGenerations
{
    u16 move;
    u16 generations;
};

struct TeachableGenerationsEntry
{
    const u16 *teachableLearnset; // the species' expansion teachable learnset
    const struct TeachableGenerations *moves;
    u16 present; // the generations whose games have the species at all
};

extern const struct TeachableGenerationsEntry gTeachableGenerations[];
extern const u32 gTeachableGenerationsCount;

// Each generation's level-up learnsets, all in the same order
// (src/data/pokemon/level_up_learnset_index.h): gen 9's in src/pokemon.c, the others in
// src/universe_learnsets_gen*.c
extern const struct LevelUpMove *const gLevelUpLearnsetsGen1[];
extern const struct LevelUpMove *const gLevelUpLearnsetsGen2[];
extern const struct LevelUpMove *const gLevelUpLearnsetsGen3[];
extern const struct LevelUpMove *const gLevelUpLearnsetsGen4[];
extern const struct LevelUpMove *const gLevelUpLearnsetsGen5[];
extern const struct LevelUpMove *const gLevelUpLearnsetsGen6[];
extern const struct LevelUpMove *const gLevelUpLearnsetsGen7[];
extern const struct LevelUpMove *const gLevelUpLearnsetsGen8[];
extern const struct LevelUpMove *const gLevelUpLearnsetsGen9[];
extern const u32 gLevelUpLearnsetsCount;

// The unlocked generations, bit g for generation g
u32 GetUnlockedGenerations(void);
// Called when a map loads: the region it is in is now started
void MarkCurrentRegionStarted(void);
// The player's Pokémon's level-up learnset: every unlocked generation's, merged
const struct LevelUpMove *GetPlayerLevelUpLearnset(enum Species species);
// Whether a TM (not an HM: those always teach as expansion says) may teach the move now
bool32 CanTmTeachMoveNow(enum Species species, enum Move move);

#endif // GUARD_UNIVERSE_LEARNSETS_H
