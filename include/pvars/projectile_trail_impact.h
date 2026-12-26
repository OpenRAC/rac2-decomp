#ifndef PVARS_PROJECTILE_TRAIL_IMPACT_H
#define PVARS_PROJECTILE_TRAIL_IMPACT_H

#include "common.h"

struct Moby;

/*
 * Class 934.
 * Its update: projectile_update_trail_impact.
 */
typedef struct ProjectileTrailImpactVars {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ u32 unk_38;
    /* 0x3C */ void *unk_3C;
    /* 0x40 */ f32 speed;
    /* 0x44 */ u8 pad_44[0x4];
    /* 0x48 */ struct Moby *child;
} ProjectileTrailImpactVars;

#endif /* PVARS_PROJECTILE_TRAIL_IMPACT_H */
