// Pokémon Universe: Johto's sprite animations that the Gen 2 port lacks.

// Sprout Tower's central pillar (OBJ_EVENT_GFX_TOWER_BEAM) sways: its five frames forward
// and back, without end, whichever way it faces (it never walks: MOVEMENT_TYPE_NONE). The
// port named a movement type for it but wrote no code; the pace is ours (about 1.3 s a sway).
static const union AnimCmd sAnim_GsTowerBeamSway[] =
{
    ANIMCMD_FRAME(0, 10),
    ANIMCMD_FRAME(1, 10),
    ANIMCMD_FRAME(2, 10),
    ANIMCMD_FRAME(3, 10),
    ANIMCMD_FRAME(4, 10),
    ANIMCMD_FRAME(3, 10),
    ANIMCMD_FRAME(2, 10),
    ANIMCMD_FRAME(1, 10),
    ANIMCMD_JUMP(0),
};

// Every standard animation (all ANIM_STD_COUNT of them, so no lookup reads past the table).
static const union AnimCmd *const sAnimTable_GsTowerBeam[ANIM_STD_COUNT] = {
    [0 ... ANIM_STD_COUNT - 1] = sAnim_GsTowerBeamSway,
};
