#ifndef PVARS_BREAKABLE_PICKUP_SPAWNER_H
#define PVARS_BREAKABLE_PICKUP_SPAWNER_H

#include "structs/moby_blocks.h"

/*
 * Class 4551.
 * Its update: UpdateBreakablePickupSpawner.
 */
typedef struct BreakablePickupSpawnerVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ u8 pad_50[0x10];
} BreakablePickupSpawnerVars;

typedef char BreakablePickupSpawnerVarsSizeCheck[(sizeof(BreakablePickupSpawnerVars) == 0x60) ? 1 : -1];

#endif /* PVARS_BREAKABLE_PICKUP_SPAWNER_H */
