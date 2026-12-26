#ifndef PVARS_ROTATING_PIECE_H
#define PVARS_ROTATING_PIECE_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 2163.
 * Its update: rotating_piece_update.
 */
typedef struct RotatingPieceVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 heading;
    /* 0x14 */ s32 step;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ struct Moby *child;
} RotatingPieceVars;

typedef char RotatingPieceVarsSizeCheck[(sizeof(RotatingPieceVars) == 0x20) ? 1 : -1];

#endif /* PVARS_ROTATING_PIECE_H */
