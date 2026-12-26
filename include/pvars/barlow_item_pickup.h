#ifndef PVARS_BARLOW_ITEM_PICKUP_H
#define PVARS_BARLOW_ITEM_PICKUP_H

#include "common.h"

/*
 * Class 4671.
 * Its update: barlow_item_pickup_trigger_update.
 */
typedef struct BarlowItemPickupVars {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x8];
} BarlowItemPickupVars;

typedef char BarlowItemPickupVarsSizeCheck[(sizeof(BarlowItemPickupVars) == 0x10) ? 1 : -1];

#endif /* PVARS_BARLOW_ITEM_PICKUP_H */
