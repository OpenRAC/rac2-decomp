#ifndef PVARS_DEBRIS_PIECE_H
#define PVARS_DEBRIS_PIECE_H

#include "common.h"

/*
 * Classes 2599, 2600.
 * Its update: debris_l01_piece_update.
 */
typedef struct DebrisPieceVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 height;
    /* 0x0C */ u8 pad_0C[0xC];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x14];
    /* 0x30 */ s32 timer;
    /* 0x34 */ u8 pad_34[0x4];
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
} DebrisPieceVars;

#endif /* PVARS_DEBRIS_PIECE_H */
