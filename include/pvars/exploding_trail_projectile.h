#ifndef PVARS_EXPLODING_TRAIL_PROJECTILE_H
#define PVARS_EXPLODING_TRAIL_PROJECTILE_H

#include "common.h"

/*
 * Class 3755.
 * Its update: UpdateExplodingTrailProjectile.
 */
typedef struct ExplodingTrailProjectileVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 light;
    /* 0x1C */ f32 angle;
    /* 0x20 */ f32 velocity[4];
    /* 0x30 */ s32 effect_slot;
    /* 0x34 */ void *target;
} ExplodingTrailProjectileVars;

#endif /* PVARS_EXPLODING_TRAIL_PROJECTILE_H */
