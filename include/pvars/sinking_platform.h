#ifndef PVARS_SINKING_PLATFORM_H
#define PVARS_SINKING_PLATFORM_H

#include "structs/moby_blocks.h"

/*
 * Class 4721.
 * Its update: sinking_l19_platform_update.
 */
typedef struct SinkingPlatformVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ MobyRide ride;
    /* 0x60 */ f32 unk_60[4];
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ s32 timer;
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ u8 pad_84[0xC];
} SinkingPlatformVars;

typedef char SinkingPlatformVarsSizeCheck[(sizeof(SinkingPlatformVars) == 0x90) ? 1 : -1];

#endif /* PVARS_SINKING_PLATFORM_H */
