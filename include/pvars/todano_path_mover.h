#ifndef PVARS_TODANO_PATH_MOVER_H
#define PVARS_TODANO_PATH_MOVER_H

#include "structs/moby_blocks.h"

/*
 * Classes 4038, 4039, 4040.
 * Its update: UpdateTodanoPathMover.
 */
typedef struct TodanoPathMoverVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ f32 unk_050[4];
    /* 0x060 */ u8 pad_060[0x7C];
    /* 0x0DC */ s32 unk_0DC;
    /* 0x0E0 */ s32 unk_0E0;
    /* 0x0E4 */ u8 pad_0E4[0x8];
    /* 0x0EC */ s32 extent;
    /* 0x0F0 */ f32 unk_0F0;
    /* 0x0F4 */ u8 pad_0F4[0x1C];
} TodanoPathMoverVars;

typedef char TodanoPathMoverVarsSizeCheck[(sizeof(TodanoPathMoverVars) == 0x110) ? 1 : -1];

#endif /* PVARS_TODANO_PATH_MOVER_H */
