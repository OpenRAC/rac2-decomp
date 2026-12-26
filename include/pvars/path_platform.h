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
    /* 0x50 */ MobyPush push;
    /* 0xA0 */ MobyRide ride;
    /* 0xE0 */ s32 path;
    /* 0xE4 */ f32 offset_y;
    /* 0xE8 */ f32 offset_z;
    /* 0xEC */ f32 offset_x;
} PathPlatformVars;

typedef char PathPlatformVarsSizeCheck[(sizeof(PathPlatformVars) == 0xF0) ? 1 : -1];

#endif /* PVARS_PATH_PLATFORM_H */
