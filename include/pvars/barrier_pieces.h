#ifndef PVARS_BARRIER_PIECES_H
#define PVARS_BARRIER_PIECES_H

#include "common.h"

/*
 * Class 3389.
 * Its update: barrier_pieces_update.
 */
typedef struct BarrierPiecesVars {
    /* 0x000 */ f32 up[4];
    /* 0x010 */ s32 nearest;
    /* 0x014 */ s16 piece_count;
    /* 0x016 */ s16 group;
    /* 0x018 */ u8 pad_018[0x88];
    /* 0x0A0 */ f32 height;
    /* 0x0A4 */ s32 kind;
    /* 0x0A8 */ s32 timer;
    /* 0x0AC */ f32 hits_left;
    /* 0x0B0 */ f32 angle;
    /* 0x0B4 */ u8 pad_0B4[0x8];
    /* 0x0BC */ f32 amplitude;
    /* 0x0C0 */ f32 turn_speed;
    /* 0x0C4 */ f32 phase;
    /* 0x0C8 */ s32 is_moving;
    /* 0x0CC */ s32 unk_0CC;
    /* 0x0D0 */ u8 pad_0D0[0x4D];
    /* 0x11D */ u8 unk_11D;
    /* 0x11E */ u8 pad_11E[0x1BD2];
} BarrierPiecesVars;

typedef char BarrierPiecesVarsSizeCheck[(sizeof(BarrierPiecesVars) == 0x1CF0) ? 1 : -1];

#endif /* PVARS_BARRIER_PIECES_H */
