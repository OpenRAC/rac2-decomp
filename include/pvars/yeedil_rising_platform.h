#ifndef PVARS_YEEDIL_RISING_PLATFORM_H
#define PVARS_YEEDIL_RISING_PLATFORM_H

#include "structs/moby_blocks.h"

/*
 * Class 4739.
 * Its update: rising_l20_platform_update.
 */
typedef struct YeedilRisingPlatformVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ u8 pad_20[0x40];
    /* 0x60 */ f32 unk_60[4];
    /* 0x70 */ f32 unk_70[4];
    /* 0x80 */ f32 rise;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ u32 unk_8C;
    /* 0x90 */ f32 progress;
    /* 0x94 */ u8 pad_94[0xC];
} YeedilRisingPlatformVars;

typedef char YeedilRisingPlatformVarsSizeCheck[(sizeof(YeedilRisingPlatformVars) == 0xA0) ? 1 : -1];

#endif /* PVARS_YEEDIL_RISING_PLATFORM_H */
