#ifndef PVARS_OOZLA_PATH_FLYING_H
#define PVARS_OOZLA_PATH_FLYING_H

#include "structs/moby_blocks.h"

/*
 * Class 1564.
 * Its update: path_flying_target_update.
 */
typedef struct OozlaPathFlyingVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ s32 path;
    /* 0x54 */ f32 bob;
    /* 0x58 */ f32 start_amount;
    /* 0x5C */ f32 path_distance;
    /* 0x60 */ f32 up[4];
    /* 0x70 */ s32 is_loop;
    /* 0x74 */ f32 speed;
    /* 0x78 */ s32 timer;
    /* 0x7C */ u8 pad_7C[0x4];
} OozlaPathFlyingVars;

typedef char OozlaPathFlyingVarsSizeCheck[(sizeof(OozlaPathFlyingVars) == 0x80) ? 1 : -1];

#endif /* PVARS_OOZLA_PATH_FLYING_H */
