#ifndef PVARS_PROXIMITY_PICKUP_H
#define PVARS_PROXIMITY_PICKUP_H

#include "common.h"

/*
 * Class 4681.
 * Its update: UpdateProximityPickup.
 */
typedef struct ProximityPickupVars {
    /* 0x00 */ s32 target_index;
    /* 0x04 */ u8 pad_04[0xC];
} ProximityPickupVars;

typedef char ProximityPickupVarsSizeCheck[(sizeof(ProximityPickupVars) == 0x10) ? 1 : -1];

#endif /* PVARS_PROXIMITY_PICKUP_H */
