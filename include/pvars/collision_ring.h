#ifndef PVARS_COLLISION_RING_H
#define PVARS_COLLISION_RING_H

#include "common.h"

/*
 * Its update: UpdateCollisionRing.
 */
typedef struct CollisionRingVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2_c;
    /* 0x30 */ u8 pad_30[0x4];
    /* 0x34 */ f32 unk_34;
} CollisionRingVars;

#endif /* PVARS_COLLISION_RING_H */
