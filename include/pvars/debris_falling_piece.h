#ifndef PVARS_DEBRIS_FALLING_PIECE_H
#define PVARS_DEBRIS_FALLING_PIECE_H

#include "common.h"

/*
 * Class 428.
 * Its update: debris_update_falling_piece.
 */
typedef struct DebrisFallingPieceVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 fall_speed;
    /* 0x0C */ u8 pad_0C[0x10];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ f32 min_fall;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
} DebrisFallingPieceVars;

#endif /* PVARS_DEBRIS_FALLING_PIECE_H */
