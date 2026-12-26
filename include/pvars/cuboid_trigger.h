#ifndef PVARS_CUBOID_TRIGGER_H
#define PVARS_CUBOID_TRIGGER_H

#include "common.h"

/*
 * Class 4436.
 * Its update: UpdateCuboidTrigger.
 */
typedef struct CuboidTriggerVars {
    /* 0x00 */ s32 linked_moby;
    /* 0x04 */ s32 cuboid_index;
    /* 0x08 */ s32 watched_group;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ s32 linked_moby_2;
    /* 0x14 */ u8 pad_14[0x1C];
} CuboidTriggerVars;

typedef char CuboidTriggerVarsSizeCheck[(sizeof(CuboidTriggerVars) == 0x30) ? 1 : -1];

#endif /* PVARS_CUBOID_TRIGGER_H */
