#ifndef PVARS_EASED_PLATFORM_H
#define PVARS_EASED_PLATFORM_H

#include "structs/moby_blocks.h"

/*
 * Class 4687.
 * Its update: eased_platform_update.
 */
typedef struct EasedPlatformVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ u8 pad_20[0x3C];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ f32 unk_60[4];
    /* 0x70 */ f32 unk_70[4];
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ u8 unk_90;
    /* 0x91 */ u8 pad_91[0x1];
    /* 0x92 */ u8 unk_92;
    /* 0x93 */ u8 unk_93;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad_9C[0x4];
} EasedPlatformVars;

typedef char EasedPlatformVarsSizeCheck[(sizeof(EasedPlatformVars) == 0xA0) ? 1 : -1];

#endif /* PVARS_EASED_PLATFORM_H */
