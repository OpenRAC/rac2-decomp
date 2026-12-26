#ifndef PVARS_FUSE_H
#define PVARS_FUSE_H

#include "structs/moby_blocks.h"

/*
 * Class 3660.
 * Its update: siberius_turret_update.
 */
typedef struct FuseVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ u8 pad_50[0x4];
    /* 0x54 */ f32 swing_angle;
    /* 0x58 */ f32 start_z;
    /* 0x5C */ u8 pad_5C[0x4];
    /* 0x60 */ f32 start_yaw;
    /* 0x64 */ u8 pad_64[0x2C];
} FuseVars;

typedef char FuseVarsSizeCheck[(sizeof(FuseVars) == 0x90) ? 1 : -1];

#endif /* PVARS_FUSE_H */
