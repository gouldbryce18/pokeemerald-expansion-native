#ifndef GUARD_CONFIG_GENERAL_H
#define GUARD_CONFIG_GENERAL_H

// In the Generation 3 games, Asserts were used in various debug builds.
// Ruby/Sapphire and Emerald do not have these asserts while Fire Red
// still has them in the ROM. This is because the developers forgot
// to define NDEBUG before release, however this has been changed as
// Ruby's actual debug build does not use the AGBPrint features.
//
// Use `make release` to automatically enable NDEBUG.
#ifdef RELEASE
#define NDEBUG
#endif

// printf debugging is now enabled by default. This allows
// the various AGBPrint functions to be used. (See include/gba/isagbprint.h).
// See below for enabling different pretty printing versions.
// To disable printf debugging, build a release build using `make release`.

#ifndef NDEBUG

#define PRETTY_PRINT_MINI_PRINTF (0)
#define PRETTY_PRINT_LIBC (1)

#define LOG_HANDLER_AGB_PRINT (0)
#define LOG_HANDLER_NOCASH_PRINT (1)
#define LOG_HANDLER_MGBA_PRINT (2)

// Use this switch to choose a handler for pretty printing.
// NOTE: mini_printf supports a custom pretty printing formatter to display preproc encoded strings. (%S)
//       some libc distributions (especially dkp arm-libc) will fail to link pretty printing.
#define PRETTY_PRINT_HANDLER (PRETTY_PRINT_MINI_PRINTF)

// Use this switch to choose a handler for printf output.
// NOTE: These will only work on the respective emulators and should not be used in a productive environment.
//       Some emulators or real hardware might (and is allowed to) crash if they are used.
//       AGB_PRINT is supported on respective debug units.

#define LOG_HANDLER (LOG_HANDLER_MGBA_PRINT)
#endif

// Uncomment to fix some identified minor bugs
#define BUGFIX

// Various undefined behavior bugs may or may not prevent compilation with
// newer compilers. So always fix them when using a modern compiler.
#if MODERN || defined(BUGFIX)
#ifndef UBFIX
#define UBFIX
#endif
#endif

// Compatibility definition for other projects to detect pokeemerald-expansion
#define RHH_EXPANSION

// Legacy branch-based defines included for backwards compatibility
#define BATTLE_ENGINE
#define POKEMON_EXPANSION
#define ITEM_EXPANSION

// Generation constants used in configs to define behavior.
#define GEN_1 0
#define GEN_2 1
#define GEN_3 2
#define GEN_4 3
#define GEN_5 4
#define GEN_6 5
#define GEN_7 6
#define GEN_8 7
#define GEN_9 8
#define GEN_CHAMPIONS GEN_9 + 1
#define GEN_COUNT GEN_CHAMPIONS + 1
// Changing GEN_LATEST's value to a different Generation will change every default setting that uses it at once.
#define GEN_LATEST GEN_9

// General settings
#define EXPANSION_INTRO              TRUE    // If TRUE, a custom RHH intro will play after the vanilla copyright screen.
#if PLATFORM_NATIVE
#define SKIP_INTRO                   TRUE    // If TRUE, the copyright screen goes straight to the title screen: no RHH intro, no opening movie.
#define NEW_GAME_SKIP_BIRCH          TRUE    // If TRUE, New Game skips Professor Birch's speech and starts the game as quickstart's player (config/quickstart.h).
#endif
#define NEW_GAME_START_ROOM          TRUE    // A Hoenn new game (quickstart's, or New Game without NEW_GAME_IN_KANTO) starts in MAP_START_ROOM; its door leads into the moving truck (docs/GAME_CHANGES.md)
#define NEW_GAME_IN_KANTO            TRUE    // New Game opens as FireRed does: Oak's speech, then Red's bedroom in Pallet Town. Quickstart (SELECT on the title screen) still starts in Hoenn.
#define NEW_GAME_SKIP_OAK            TRUE    // A Kanto New Game skips Oak's speech and naming: quickstart's player (JOEY, config/quickstart.h) and rival BLUE wake in Red's bedroom (NEW_GAME_SKIP_FRLG_GUIDE then has nothing to skip).
#define MOM_MOVES_TO_NEXT_REGION     TRUE    // Test of the region changes: Mom in Red's house offers the move to Johto (the bedroom in New Bark Town); Mom in New Bark Town offers the move to Hoenn (Emerald's moving truck). Only once the region's Champion is beaten (its Hall of Fame sets FLAG_REGION_CLEARED_*).
#define NEW_GAME_SKIP_FRLG_GUIDE     TRUE    // A Kanto New Game goes straight to Oak: no controls guide, no Pikachu introduction before him (the FRLG reference build keeps them).
#define PHONEMES_SHARED              FALSE   // If TRUE, bard phonemes all reference the same sound (sound/direct_sound_samples/phonemes/shared.bin) to save ROM space.

// Measurement system constants to be used for UNITS
#define UNITS_IMPERIAL               0       // Inches, feet, pounds
#define UNITS_METRIC                 1       // meters, kilograms

#define UNITS                        UNITS_IMPERIAL
#define CHAR_DEC_SEPARATOR           CHAR_PERIOD // CHAR_PERIOD is used as a decimal separator only in the UK and the US. The rest of the world uses CHAR_COMMA.

// Naming Screen
#define AUTO_LOWERCASE_KEYBOARD      GEN_LATEST  // Starting in GEN_6, after entering the first uppercase character, the keyboard switches to lowercase letters.

#endif // GUARD_CONFIG_GENERAL_H
