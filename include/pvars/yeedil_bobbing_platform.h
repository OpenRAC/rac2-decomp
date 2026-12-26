#ifndef PVARS_YEEDIL_BOBBING_PLATFORM_H
#define PVARS_YEEDIL_BOBBING_PLATFORM_H

#include "structs/moby_blocks.h"

/*
 * Class 4870.
 * Its update: bobbing_l20_platform_update.
 */
typedef struct YeedilBobbingPlatformVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ u8 pad_20[0x40];
    /* 0x60 */ f32 unk_60[4];
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 timer;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ u8 pad_84[0xC];
} YeedilBobbingPlatformVars;

typedef char YeedilBobbingPlatformVarsSizeCheck[(sizeof(YeedilBobbingPlatformVars) == 0x90) ? 1 : -1];

#endif /* PVARS_YEEDIL_BOBBING_PLATFORM_H */
