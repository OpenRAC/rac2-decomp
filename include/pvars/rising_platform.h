#ifndef PVARS_RISING_PLATFORM_H
#define PVARS_RISING_PLATFORM_H

#include "structs/moby_blocks.h"

/*
 * Class 2121.
 * Its update: rising_l06_platform_update.
 */
typedef struct RisingPlatformVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ u8 pad_20[0x3C];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ u8 pad_6C[0x8];
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ f32 unk_80[4];
    /* 0x90 */ f32 unk_90[4];
    /* 0xA0 */ u8 pad_A0[0x10];
    /* 0xB0 */ s32 handle;
    /* 0xB4 */ u8 pad_B4[0xC];
} RisingPlatformVars;

typedef char RisingPlatformVarsSizeCheck[(sizeof(RisingPlatformVars) == 0xC0) ? 1 : -1];

#endif /* PVARS_RISING_PLATFORM_H */
