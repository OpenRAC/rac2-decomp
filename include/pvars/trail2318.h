#ifndef PVARS_TRAIL2318_H
#define PVARS_TRAIL2318_H

#include "structs/moby_blocks.h"

/*
 * Class 2318.
 * Its update: trail_follow_update.
 */
typedef struct Trail2318Vars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ u8 pad_50[0x3C];
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ f32 unk_90[4];
} Trail2318Vars;

typedef char Trail2318VarsSizeCheck[(sizeof(Trail2318Vars) == 0xA0) ? 1 : -1];

#endif /* PVARS_TRAIL2318_H */
