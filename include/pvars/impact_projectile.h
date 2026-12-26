#ifndef PVARS_IMPACT_PROJECTILE_H
#define PVARS_IMPACT_PROJECTILE_H

#include "common.h"

/*
 * Class 3322.
 * Its update: UpdateImpactProjectile.
 */
typedef struct ImpactProjectileVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ void *owner;
    /* 0x14 */ f32 damage;
    /* 0x18 */ u8 pad_18[0xC];
    /* 0x24 */ s32 frames;
} ImpactProjectileVars;

#endif /* PVARS_IMPACT_PROJECTILE_H */
