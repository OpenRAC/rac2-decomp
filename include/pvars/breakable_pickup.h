#ifndef PVARS_BREAKABLE_PICKUP_H
#define PVARS_BREAKABLE_PICKUP_H

#include "common.h"

/*
 * Class 4773.
 * Its update: breakable_pickup_update.
 */
typedef struct BreakablePickupVars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ s32 pickup_bit;
    /* 0x08 */ u8 pad_08[0x8];
} BreakablePickupVars;

typedef char BreakablePickupVarsSizeCheck[(sizeof(BreakablePickupVars) == 0x10) ? 1 : -1];

#endif /* PVARS_BREAKABLE_PICKUP_H */
