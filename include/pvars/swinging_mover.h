#ifndef PVARS_SWINGING_MOVER_H
#define PVARS_SWINGING_MOVER_H

#include "structs/moby_blocks.h"

/*
 * Class 2788.
 * Its update: swinging_mover_update.
 */
typedef struct SwingingMoverVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x3C];
    /* 0x05C */ s32 unk_05C;
    /* 0x060 */ f32 unk_060[4];
    /* 0x070 */ s32 unk_070;
    /* 0x074 */ s32 cuboid_index;
    /* 0x078 */ s32 sound;
    /* 0x07C */ f32 angle_step;
    /* 0x080 */ f32 unk_080;
    /* 0x084 */ f32 unk_084;
    /* 0x088 */ f32 unk_088;
    /* 0x08C */ s32 timer;
    /* 0x090 */ f32 unk_090[4];
    /* 0x0A0 */ f32 unk_0A0[4];
    /* 0x0B0 */ f32 unk_0B0[4];
    /* 0x0C0 */ f32 unk_0C0[4];
    /* 0x0D0 */ u8 pad_0D0[0x40];
} SwingingMoverVars;

typedef char SwingingMoverVarsSizeCheck[(sizeof(SwingingMoverVars) == 0x110) ? 1 : -1];

#endif /* PVARS_SWINGING_MOVER_H */
