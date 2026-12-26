#ifndef PVARS_PULSING_PLATFORM_LINKED_H
#define PVARS_PULSING_PLATFORM_LINKED_H

#include "structs/moby_blocks.h"

/*
 * Class 3195.
 * Its update: pulsing_platform_linked_update.
 */
typedef struct PulsingPlatformLinkedVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ u8 pad_20[0x3C];
    /* 0x5C */ u32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ u8 pad_64[0x4];
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ s32 sound;
    /* 0x78 */ u8 pad_78[0x8];
    /* 0x80 */ f32 unk_80[4];
} PulsingPlatformLinkedVars;

typedef char PulsingPlatformLinkedVarsSizeCheck[(sizeof(PulsingPlatformLinkedVars) == 0x90) ? 1 : -1];

#endif /* PVARS_PULSING_PLATFORM_LINKED_H */
