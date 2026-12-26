#ifndef PVARS_CYCLING_PLATFORM_H
#define PVARS_CYCLING_PLATFORM_H

#include "structs/moby_blocks.h"

/*
 * Class 4678.
 * Its update: cycling_platform_update.
 */
typedef struct CyclingPlatformVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ u8 pad_20[0x3C];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ f32 unk_60[4];
    /* 0x70 */ f32 speed;
    /* 0x74 */ s32 duration;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s32 timer;
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ f32 unk_8C;
} CyclingPlatformVars;

typedef char CyclingPlatformVarsSizeCheck[(sizeof(CyclingPlatformVars) == 0x90) ? 1 : -1];

#endif /* PVARS_CYCLING_PLATFORM_H */
