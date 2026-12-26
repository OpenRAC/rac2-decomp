#ifndef PVARS_COLLISION_TRIGGERED_SPAWNER_H
#define PVARS_COLLISION_TRIGGERED_SPAWNER_H

#include "common.h"

/*
 * Class 2481 (MOBY_CLASS_TRASH_CAN).
 * Its update: UpdateCollisionTriggeredSpawner.
 */
typedef struct CollisionTriggeredSpawnerVars {
    /* 0x00 */ u8 pad_00[0x84];
    /* 0x84 */ s32 dialogue;
    /* 0x88 */ u8 pad_88[0x18];
} CollisionTriggeredSpawnerVars;

typedef char CollisionTriggeredSpawnerVarsSizeCheck[(sizeof(CollisionTriggeredSpawnerVars) == 0xA0) ? 1 : -1];

#endif /* PVARS_COLLISION_TRIGGERED_SPAWNER_H */
