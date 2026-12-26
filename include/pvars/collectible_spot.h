#ifndef PVARS_COLLECTIBLE_SPOT_H
#define PVARS_COLLECTIBLE_SPOT_H

#include "common.h"

/*
 * Class 4478.
 * Its update: collectible_spot_update.
 */
typedef struct CollectibleSpotVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ s32 slot;
    /* 0x24 */ u8 pad_24[0xC];
} CollectibleSpotVars;

typedef char CollectibleSpotVarsSizeCheck[(sizeof(CollectibleSpotVars) == 0x30) ? 1 : -1];

#endif /* PVARS_COLLECTIBLE_SPOT_H */
