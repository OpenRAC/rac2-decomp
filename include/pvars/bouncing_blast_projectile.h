#ifndef PVARS_BOUNCING_BLAST_PROJECTILE_H
#define PVARS_BOUNCING_BLAST_PROJECTILE_H

#include "common.h"

/*
 * Class 3790.
 * Its update: UpdateBouncingBlastProjectile.
 */
typedef struct BouncingBlastProjectileVars {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ f32 quaternion[4];
    /* 0x20 */ s16 trail_delay;
    /* 0x22 */ s16 life;
    /* 0x24 */ s32 range;
    /* 0x28 */ s32 effect_slot;
} BouncingBlastProjectileVars;

#endif /* PVARS_BOUNCING_BLAST_PROJECTILE_H */
