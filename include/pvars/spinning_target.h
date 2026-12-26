#ifndef PVARS_SPINNING_TARGET_H
#define PVARS_SPINNING_TARGET_H

#include "structs/moby_blocks.h"

/*
 * Class 4344.
 * Its update: spinning_target_update.
 */
typedef struct SpinningTargetVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ ColorFade fade;
    /* 0x60 */ u8 pad_60[0x4];
    /* 0x64 */ f32 spin_speed;
    /* 0x68 */ s32 sound;
    /* 0x6C */ u8 pad_6C[0x4];
} SpinningTargetVars;

typedef char SpinningTargetVarsSizeCheck[(sizeof(SpinningTargetVars) == 0x70) ? 1 : -1];

#endif /* PVARS_SPINNING_TARGET_H */
