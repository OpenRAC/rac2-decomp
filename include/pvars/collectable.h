#ifndef PVARS_COLLECTABLE_H
#define PVARS_COLLECTABLE_H

#include "common.h"

/*
 * Class 1271.
 * Its update: collectable_update.
 */
typedef struct CollectableVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ s32 next_state;
    /* 0x24 */ s32 linked_group;
    /* 0x28 */ s32 cuboid_index;
    /* 0x2C */ s32 group_id;
} CollectableVars;

typedef char CollectableVarsSizeCheck[(sizeof(CollectableVars) == 0x30) ? 1 : -1];

#endif /* PVARS_COLLECTABLE_H */
