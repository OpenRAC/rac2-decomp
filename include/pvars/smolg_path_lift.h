#ifndef PVARS_SMOLG_PATH_LIFT_H
#define PVARS_SMOLG_PATH_LIFT_H

#include "structs/moby_blocks.h"

/*
 * Class 2215.
 * Its update: UpdateSmolgPathLift.
 */
typedef struct SmolgPathLiftVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ u8 pad_50[0x80];
    /* 0xD0 */ s32 path_ref;
    /* 0xD4 */ u8 pad_D4[0x1C];
} SmolgPathLiftVars;

typedef char SmolgPathLiftVarsSizeCheck[(sizeof(SmolgPathLiftVars) == 0xF0) ? 1 : -1];

#endif /* PVARS_SMOLG_PATH_LIFT_H */
