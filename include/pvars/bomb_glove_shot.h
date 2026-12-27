#ifndef PVARS_BOMB_GLOVE_SHOT_H
#define PVARS_BOMB_GLOVE_SHOT_H

#include "common.h"

/*
 * A bomb in the air, from the Bomb Glove: both kinds take their damage from ITEM_BOMB_GLOVE's row.
 * Every level has its own copy of the two updates.
 */
typedef struct BombGloveShotVars {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ u8 pad_10[0x4];
    /* 0x14 */ s32 flight; /* first kind: 1 once it fell in water; second kind: frames in the air */
    /* 0x18 */ s32 time_left; /* it goes off at 0 */
    /* 0x1C */ s32 effect_slot;
    /* 0x20 */ u8 pad_20[0x84];
    /* 0xA4 */ s32 unk_A4;
    /* 0xA8 */ u8 pad_A8[0x14];
    /* 0xBC */ s32 unk_BC;
} BombGloveShotVars;

#endif /* PVARS_BOMB_GLOVE_SHOT_H */
