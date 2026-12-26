#ifndef PVARS_BOLDAN_VERTICAL_PLATFORM_H
#define PVARS_BOLDAN_VERTICAL_PLATFORM_H

#include "structs/moby_blocks.h"

/*
 * Class 4461.
 * Its update: UpdateBoldanVerticalPlatform.
 */
typedef struct BoldanVerticalPlatformVars {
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
    /* 0xB0 */ s32 sound_id;
    /* 0xB4 */ s32 unk_B4;
    /* 0xB8 */ void *unk_B8;
    /* 0xBC */ s32 unk_BC;
} BoldanVerticalPlatformVars;

typedef char BoldanVerticalPlatformVarsSizeCheck[(sizeof(BoldanVerticalPlatformVars) == 0xC0) ? 1 : -1];

#endif /* PVARS_BOLDAN_VERTICAL_PLATFORM_H */
