#ifndef PVARS_COLLECTIBLE_PICKUP_H
#define PVARS_COLLECTIBLE_PICKUP_H

#include "common.h"

/*
 * Class 3171.
 * Its update: collectible_pickup_update.
 */
typedef struct CollectiblePickupVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 cuboid_index;
    /* 0x08 */ s32 is_taken;
    /* 0x0C */ u8 pad_0C[0x4];
} CollectiblePickupVars;

typedef char CollectiblePickupVarsSizeCheck[(sizeof(CollectiblePickupVars) == 0x10) ? 1 : -1];

#endif /* PVARS_COLLECTIBLE_PICKUP_H */
