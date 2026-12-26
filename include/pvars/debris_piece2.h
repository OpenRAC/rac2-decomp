#ifndef PVARS_DEBRIS_PIECE2_H
#define PVARS_DEBRIS_PIECE2_H

#include "common.h"

/*
 * Classes 2877, 2878, 2879, 2880.
 * Its update: debris_l04_piece_update.
 */
typedef struct DebrisPiece2Vars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 angles[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ s16 timer;
    /* 0x32 */ u16 unk_32;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ f32 unk_38;
} DebrisPiece2Vars;

#endif /* PVARS_DEBRIS_PIECE2_H */
