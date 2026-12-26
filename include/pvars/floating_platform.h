#ifndef PVARS_FLOATING_PLATFORM_H
#define PVARS_FLOATING_PLATFORM_H

#include "structs/moby_blocks.h"

/*
 * Class 2849.
 * Its update: UpdateFloatingPlatform.
 */
typedef struct FloatingPlatformVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ u8 pad_50[0x40];
    /* 0x90 */ f32 rotation_b[4];
    /* 0xA0 */ u8 pad_A0[0x10];
    /* 0xB0 */ f32 unk_B0[4];
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ s32 unk_C4;
    /* 0xC8 */ void *attached;
    /* 0xCC */ u8 pad_CC[0x14];
} FloatingPlatformVars;

typedef char FloatingPlatformVarsSizeCheck[(sizeof(FloatingPlatformVars) == 0xE0) ? 1 : -1];

#endif /* PVARS_FLOATING_PLATFORM_H */
