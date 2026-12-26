#ifndef PVARS_TRIGGERED_TRANSFORM_MOVER_H
#define PVARS_TRIGGERED_TRANSFORM_MOVER_H

#include "structs/moby_blocks.h"

/*
 * Classes 2717, 2727.
 * Its update: UpdateTriggeredTransformMover.
 */
typedef struct TriggeredTransformMoverVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ u8 pad_20[0x40];
    /* 0x60 */ f32 unk_60[4];
    /* 0x70 */ f32 unk_70[4];
    /* 0x80 */ f32 unk_80[4];
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ f32 unk_98;
    /* 0x9C */ u8 pad_9C[0x4];
    /* 0xA0 */ s32 cuboid_index;
    /* 0xA4 */ f32 unk_A4;
    /* 0xA8 */ u8 unk_A8;
    /* 0xA9 */ u8 unk_A9;
    /* 0xAA */ s16 unk_AA;
    /* 0xAC */ f32 unk_AC;
    /* 0xB0 */ s32 timer;
    /* 0xB4 */ u8 pad_B4[0x4];
    /* 0xB8 */ s32 unk_B8;
    /* 0xBC */ u8 pad_BC[0x4];
} TriggeredTransformMoverVars;

typedef char TriggeredTransformMoverVarsSizeCheck[(sizeof(TriggeredTransformMoverVars) == 0xC0) ? 1 : -1];

#endif /* PVARS_TRIGGERED_TRANSFORM_MOVER_H */
