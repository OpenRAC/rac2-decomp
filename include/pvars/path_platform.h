#ifndef PVARS_PATH_PLATFORM_H
#define PVARS_PATH_PLATFORM_H

#include "structs/moby_blocks.h"

/*
 * Classes 2763, 2764, 3626.
 * Its update: path_platform_update.
 */
typedef struct PathPlatformVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ u8 pad_50[0x38];
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ u8 pad_8C[0x50];
    /* 0xDC */ s32 unk_DC;
    /* 0xE0 */ s32 path;
    /* 0xE4 */ f32 unk_E4;
    /* 0xE8 */ f32 unk_E8;
    /* 0xEC */ f32 unk_EC;
} PathPlatformVars;

typedef char PathPlatformVarsSizeCheck[(sizeof(PathPlatformVars) == 0xF0) ? 1 : -1];

#endif /* PVARS_PATH_PLATFORM_H */
