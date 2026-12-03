#include "global.h"
#include "universe.h"
#include "config/general.h"
#include "constants/global.h"
#include "constants/rgb.h"
#include "decompress.h"
#include "graphics.h"
#include "main.h"
#include "overworld.h"
#include "palette.h"
#include "config/quickstart.h"
#include "quickstart.h"
#include "random.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"


#define TAG_SKIP_INTRO 2000

// Pokémon Universe: TRUE when the new game begins in Kanto (QuickstartKanto,
// the main menu's New Game with NEW_GAME_SKIP_OAK), not Hoenn
static bool8 sQuickstartInKanto = FALSE;

static const u32 gQuickstartHudGfx[] = INCGFX_U32("graphics/quickstart/quickstart_hud.png", ".4bpp.smol");
#if FIRERED
static const u16 gQuickstartHudPal[] = INCGFX_U16("graphics/quickstart/firered.pal", ".gbapal");
#elif LEAFGREEN
static const u16 gQuickstartHudPal[] = INCGFX_U16("graphics/quickstart/leafgreen.pal", ".gbapal");
#else
static const u16 gQuickstartHudPal[] = INCGFX_U16("graphics/quickstart/emerald.pal", ".gbapal");
#endif

static const struct OamData sQuickstartHudOam = {
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x32),
    .x = 0,
    .size = SPRITE_SIZE(64x32),
    .priority = 0,
    .paletteNum = 0,
};

static const struct SpriteTemplate sQuickstartHudTemplate = {
    .tileTag = TAG_SKIP_INTRO,
    .paletteTag = TAG_SKIP_INTRO,
    .oam = &sQuickstartHudOam,
    .anims = gDummySpriteAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_QuickstartHud = {
    .data = gQuickstartHudGfx,
    .size = 0x200,
    .tag = TAG_SKIP_INTRO
};
static const struct SpritePalette sSpritePalette_QuickstartHud = {
    .data = gQuickstartHudPal,
    .tag = TAG_SKIP_INTRO
};

static inline enum Gender SetQuickstartPlayerGender()
{
    switch (QUICKSTART_GENDER)
    {
        case GENDER_MALE:
            return MALE;
        case GENDER_FEMALE:
            return FEMALE;
        case GENDER_RANDOM:
        default:
            return RandomPercentage(RNG_NONE, 50) ? FEMALE : MALE;
    }
}

static void CB2_SkipToNewGame(void)
{
#if IS_FRLG
    static const u8 sText_PlayerMale[] = _("RED");
    static const u8 sText_PlayerFemale[] = _("LEAF");
    static const u8 sText_Rival[] = _("BLUE");
#else
#if PLATFORM_NATIVE
#line 82
    static const u8 sText_PlayerMale[] = _("JOEY");
#else
#line 82
    static const u8 sText_PlayerMale[] = _("BRENDAN");
#endif
#line 83
    static const u8 sText_PlayerFemale[] = _("MAY");
#endif  // IS_FRLG

    if (!UpdatePaletteFade())
    {
#if PLATFORM_NATIVE
        // What the naming screen does when it closes (src/naming_screen.c), which
        // this skips: seed the random number generator from the timers and draw
        // the trainer ID's lower half. Without it every quickstart game had
        // trainer ID 00000 and the same random numbers.
        SeedRngAndSetTrainerId();
#endif
#line 88
#if !IS_FRLG
        // Pokémon Universe: quickstart begins in Hoenn, New Game (QuickstartKanto) in Kanto,
        // with Kanto's names for a girl player and the rival
        static const u8 sText_KantoPlayerFemale[] = _("LEAF");
        static const u8 sText_KantoRival[] = _("BLUE");
        gNewGameRegion = sQuickstartInKanto ? REGION_KANTO : REGION_HOENN;
#endif
        gSaveBlock2Ptr->playerGender = SetQuickstartPlayerGender();
        const u8* textPtr = gSaveBlock2Ptr->playerGender == FEMALE ? sText_PlayerFemale : sText_PlayerMale;
#if !IS_FRLG
        if (sQuickstartInKanto && gSaveBlock2Ptr->playerGender == FEMALE)
            textPtr = sText_KantoPlayerFemale;
        if (sQuickstartInKanto)
            StringCopy_PlayerName(GetRivalNamePtr(), sText_KantoRival);
        sQuickstartInKanto = FALSE;
#endif
        StringCopy_PlayerName(gSaveBlock2Ptr->playerName, textPtr);

#if IS_FRLG
        StringCopy_PlayerName(gSaveBlock1Ptr->rivalName, sText_Rival);
#endif  // IS_FRLG

        ResetSpriteData();
        FreeAllSpritePalettes();
        ResetTasks();
        SetMainCallback2(CB2_NewGame);
    }
}

static void LoadQuickstartSpritsheetAndPal(void)
{
    LoadCompressedSpriteSheet(&sSpriteSheet_QuickstartHud);
    LoadSpritePalette(&sSpritePalette_QuickstartHud);
}

void CreateQuickstartHud(void)
{
    s16 x = QUICKSTART_HUD_X;
    s16 y = QUICKSTART_HUD_Y;

    LoadQuickstartSpritsheetAndPal();
    CreateSprite(&sQuickstartHudTemplate, x, y, 0);
}

// Pokémon Universe: quickstart's new game, begun in Kanto (Red's bedroom) instead of Hoenn
void QuickstartKanto(void)
{
    sQuickstartInKanto = TRUE;
    Quickstart();
}

void Quickstart(void)
{
    if (!gPaletteFade.active)
    {
        FadeOutBGM(4);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        SetMainCallback2(CB2_SkipToNewGame);
    }
}

