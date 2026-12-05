// deps: inspect_args.c inspect_decode.c
/*
 * test_inspect_args.c: the ranges of the facts with arguments (inspect_args.c),
 * table-driven, against expansion's own constants: an argument outside the
 * storage a reader indexes must be refused before the reader runs (var:20000 and
 * var:40000 used to index past gSaveBlock1Ptr->vars and gSpecialVars).
 */
#include "ptest.h"
#include "inspect_args.h"

#include <string.h>

#include "gba_memmap.h"

#include "global.h"
#include "constants/flags.h"
#include "constants/global.h"
#include "constants/items.h"
#include "constants/vars.h"

#include "constants/regions.h"
_Static_assert(FLAGS_COUNT == 2400 && REGION_FLAGS_START == 24576 && UNIVERSE_FLAGS_START == 28672,
               "the parse cases' flag numbers");
#include "pokemon_storage_system.h"

struct bound_case {
    const char *fact;
    size_t argument; /* which argument */
    uint32_t value;
    bool valid;
};

static const struct bound_case bound_cases[] = {
    {"party_species", 0, 0, true},
    {"party_species", 0, PARTY_SIZE - 1, true},
    {"party_species", 0, PARTY_SIZE, false},
    {"party_name", 0, PARTY_SIZE, false},
    {"party_level", 0, PARTY_SIZE - 1, true},
    {"party_extras", 0, PARTY_SIZE, false},
    {"party_move", 0, PARTY_SIZE - 1, true},
    {"party_move", 0, PARTY_SIZE, false},
    {"party_move", 1, 0, true},
    {"party_move", 1, MAX_MON_MOVES - 1, true},
    {"party_move", 1, MAX_MON_MOVES, false},
    {"bag_item_count", 0, 0, true},
    {"bag_item_count", 0, ITEMS_COUNT - 1, true},
    {"bag_item_count", 0, ITEMS_COUNT, false},
    {"pc_box_count", 0, TOTAL_BOXES_COUNT - 1, true},
    {"pc_box_count", 0, TOTAL_BOXES_COUNT, false},
    {"pc_box_species", 0, TOTAL_BOXES_COUNT - 1, true},
    {"pc_box_species", 0, TOTAL_BOXES_COUNT, false},
    /* flags: the save block's, Kanto's right after them, then Johto's and Johto's trainer
     * flags (Pokémon Universe, constants/flags_kanto.h, flags_johto.h, opponents_johto.h),
     * then the unsaved special ones, nothing between or after */
    {"flag", 0, 0, true},
    {"flag", 0, FLAGS_COUNT - 1, true},
    {"flag", 0, KANTO_FLAGS_START, true},
    {"flag", 0, KANTO_FLAGS_END, true},
    {"flag", 0, JOHTO_FLAGS_START, true},
    {"flag", 0, JOHTO_FLAGS_END, true},
    {"flag", 0, JOHTO_TRAINER_FLAGS_START, true},
    {"flag", 0, JOHTO_TRAINER_FLAGS_END, true},
    {"flag", 0, FLAGS_COUNT, false},
    {"flag", 0, REGION_FLAGS_START - 1, false},
    {"flag", 0, UNIVERSE_FLAGS_START, true},
    {"flag", 0, UNIVERSE_FLAGS_START + UNIVERSE_FLAGS_SIZE - 1, true},
    {"flag", 0, UNIVERSE_FLAGS_START + UNIVERSE_FLAGS_SIZE, false},
    {"flag", 0, SPECIAL_FLAGS_START - 1, false},
    {"flag", 0, SPECIAL_FLAGS_START, true},
    {"flag", 0, SPECIAL_FLAGS_END, true},
    {"flag", 0, SPECIAL_FLAGS_END + 1, false},
    {"flag", 0, 65535, false},
    /* variables: the save block's, then the special ones, nothing between or around */
    {"var", 0, 0, false},
    {"var", 0, VARS_START - 1, false},
    {"var", 0, VARS_START, true},
    {"var", 0, VARS_END, true},
    {"var", 0, REGION_VARS_START, true}, /* the region's, right after (constants/regions.h) */
    {"var", 0, REGION_VARS_START + REGION_VARS_SIZE - 1, true},
    {"var", 0, UNIVERSE_VARS_START, true}, /* the universe's, right after the region's */
    {"var", 0, UNIVERSE_VARS_START + UNIVERSE_VARS_SIZE - 1, true},
    {"var", 0, UNIVERSE_VARS_START + UNIVERSE_VARS_SIZE, false},
    {"var", 0, 20000, false},
    {"var", 0, SPECIAL_VARS_START - 1, false},
    {"var", 0, SPECIAL_VARS_START, true},
    {"var", 0, SPECIAL_VARS_END, true},
    {"var", 0, SPECIAL_VARS_END + 1, false},
    {"var", 0, 40000, false},
    {"var", 0, 65535, false},
    /* I/O registers by number: the page's 512 halfwords and no more */
    {"io", 0, 0, true},
    {"io", 0, GBA_IO_SIZE / 2 - 1, true},
    {"io", 0, GBA_IO_SIZE / 2, false},
    /* an argument the fact does not have */
    {"var", 1, VARS_START, false},
    {"party_species", 1, 0, false},
};

PTEST(every_argument_fact_has_the_right_bounds)
{
    for (size_t i = 0; i < sizeof bound_cases / sizeof bound_cases[0]; i++) {
        const struct bound_case *c = &bound_cases[i];
        const struct inspect_arg_spec *spec = inspect_arg_find(c->fact, strlen(c->fact));
        PT_ASSERT(spec != NULL);
        if (inspect_arg_in_range(spec, c->argument, c->value) != c->valid)
            ptest_fail_at(__FILE__, __LINE__, "%s argument %llu value %u: expected %s", c->fact,
                          (unsigned long long)c->argument, (unsigned)c->value, c->valid ? "valid" : "invalid");
    }
}

PTEST(finds_facts_by_exact_name_only)
{
    PT_ASSERT(inspect_arg_find("var", 3) != NULL);
    PT_ASSERT(inspect_arg_find("var", 2) == NULL);
    PT_ASSERT(inspect_arg_find("varx", 3) != NULL); /* only the first 3 characters count: a name is cut by the caller */
    PT_ASSERT(inspect_arg_find("va", 2) == NULL);
    PT_ASSERT(inspect_arg_find("party", 5) == NULL);
    PT_ASSERT(inspect_arg_find("", 0) == NULL);
    PT_ASSERT(inspect_arg_find("party_move", 10) != NULL);
    PT_ASSERT(inspect_arg_id(inspect_arg_find("flag", 4)) == INSPECT_ARG_FLAG);
}

struct parse_case {
    const char *fact;
    const char *text;
    int result;
    uint32_t first;
    uint32_t second;
};

static const struct parse_case parse_cases[] = {
    {"flag", "2144", 0, 2144, 0},
    {"flag", "2399", 0, 2399, 0},   /* FLAGS_COUNT - 1 */
    {"flag", "2400", -1, 0, 0},     /* FLAGS_COUNT */
    {"flag", "24575", -1, 0, 0},    /* REGION_FLAGS_START - 1 */
    {"flag", "24576", 0, 24576, 0}, /* REGION_FLAGS_START */
    {"flag", "28672", 0, 28672, 0}, /* UNIVERSE_FLAGS_START */
    {"flag", "32767", 0, 32767, 0}, /* the end of the universe's flags */
    {"flag", "32768", -1, 0, 0},    /* past it */
    {"flag", "", -1, 0, 0},
    {"flag", "16383", -1, 0, 0},
    {"flag", "16511", 0, 16511, 0},
    {"flag", "16512", -1, 0, 0},
    {"io", "0", 0, 0, 0},
    {"io", "511", 0, 511, 0},
    {"io", "512", -1, 0, 0},
    {"flag", "1:2", -1, 0, 0},
    {"flag", "-1", -1, 0, 0},
    {"flag", "12a", -1, 0, 0},
    {"var", "16384", 0, 16384, 0},
    {"var", "20000", -1, 0, 0},
    {"var", "40000", -1, 0, 0},
    {"var", "32768", 0, 32768, 0},
    {"var", "99999", -1, 0, 0},
    {"var", "100000", -1, 0, 0},
    {"party_move", "0:3", 0, 0, 3},
    {"party_move", "5:0", 0, 5, 0},
    {"party_move", "5", -1, 0, 0},
    {"party_move", "5:", -1, 0, 0},
    {"party_move", ":1", -1, 0, 0},
    {"party_move", "0:4", -1, 0, 0},
    {"party_move", "6:0", -1, 0, 0},
    {"party_move", "0:1:2", -1, 0, 0},
    {"party_level", "2:1", -1, 0, 0},
};

PTEST(parses_one_or_two_arguments_and_checks_each_range)
{
    for (size_t i = 0; i < sizeof parse_cases / sizeof parse_cases[0]; i++) {
        const struct parse_case *c = &parse_cases[i];
        const struct inspect_arg_spec *spec = inspect_arg_find(c->fact, strlen(c->fact));
        uint32_t values[INSPECT_MAX_ARGUMENTS] = {0};
        PT_ASSERT(spec != NULL);
        const int result = inspect_arg_parse(spec, c->text, values);
        if (result != c->result)
            ptest_fail_at(__FILE__, __LINE__, "%s:%s: result %d, expected %d", c->fact, c->text, result, c->result);
        if (result == 0 && (values[0] != c->first || values[1] != c->second))
            ptest_fail_at(__FILE__, __LINE__, "%s:%s: values %u,%u, expected %u,%u", c->fact, c->text,
                          (unsigned)values[0], (unsigned)values[1], (unsigned)c->first, (unsigned)c->second);
    }
}

PTEST_MAIN()
