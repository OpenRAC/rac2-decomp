#ifndef PVARS_SHIP_PART_PICKUP_H
#define PVARS_SHIP_PART_PICKUP_H

#include "common.h"

/*
 * Class 4682.
 * Its update: ship_part_pickup_update.
 */
typedef struct ShipPartPickupVars {
    /* 0x00 */ s32 guard_index;
    /* 0x04 */ u8 pad_04[0xC];
} ShipPartPickupVars;

typedef char ShipPartPickupVarsSizeCheck[(sizeof(ShipPartPickupVars) == 0x10) ? 1 : -1];

#endif /* PVARS_SHIP_PART_PICKUP_H */
