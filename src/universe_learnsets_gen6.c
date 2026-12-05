// Pokémon Universe: generation 6's level-up learnsets as a table in the order of
// src/data/pokemon/level_up_learnset_index.h (include/universe_learnsets.h). Each generation's
// file defines the same names, so each needs a file of its own.
#include "global.h"
#include "pokemon.h"
#include "universe_learnsets.h"
#include "constants/moves.h"
#include "data/pokemon/level_up_learnsets/gen_6.h"

#define LEARNSET(name) name,
const struct LevelUpMove *const gLevelUpLearnsetsGen6[] =
{
#include "data/pokemon/level_up_learnset_index.h"
};
#undef LEARNSET
