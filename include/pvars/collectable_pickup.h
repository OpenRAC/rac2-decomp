#ifndef PVARS_COLLECTABLE_PICKUP_H
#define PVARS_COLLECTABLE_PICKUP_H

#include "common.h"

/*
 * Class 750.
 * Its update: collectable_pickup_update.
 */
typedef struct CollectablePickupVars {
    /* 0x00 */ s32 visited_flag;
    /* 0x04 */ s32 frames;
    /* 0x08 */ s32 timer;
    /* 0x0C */ f32 alpha;
} CollectablePickupVars;

typedef char CollectablePickupVarsSizeCheck[(sizeof(CollectablePickupVars) == 0x10) ? 1 : -1];

#endif /* PVARS_COLLECTABLE_PICKUP_H */
