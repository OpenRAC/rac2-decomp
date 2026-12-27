#ifndef PVARS_JOBA_PATH_FOLLOWER_H
#define PVARS_JOBA_PATH_FOLLOWER_H

#include "structs/moby_blocks.h"
#include "structs/cam_override.h"

/*
 * Class 3194.
 * Its update: UpdateJobaPathFollower.
 */
typedef struct JobaPathFollowerVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ u8 pad_20[0x40];
    /* 0x60 */ s32 path;
    /* 0x64 */ s32 point;
    /* 0x68 */ CamOverride *camera;
    /* 0x6C */ s32 cuboid_index;
    /* 0x70 */ s32 slot;
    /* 0x74 */ u8 pad_74[0xC];
} JobaPathFollowerVars;

typedef char JobaPathFollowerVarsSizeCheck[(sizeof(JobaPathFollowerVars) == 0x80) ? 1 : -1];

#endif /* PVARS_JOBA_PATH_FOLLOWER_H */
