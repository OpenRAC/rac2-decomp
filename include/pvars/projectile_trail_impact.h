#ifndef PVARS_PROJECTILE_TRAIL_IMPACT_H
#define PVARS_PROJECTILE_TRAIL_IMPACT_H

#include "common.h"
#include "structs/moby.h"

struct Particle;

struct Moby;

/*
 * Class 934.
 * Its update: projectile_update_trail_impact.
 */
typedef struct ProjectileTrailImpactVars {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ u8 pad_10[0x28];
    /* 0x38 */ u32 unk_38;
    /* 0x3C */ Moby *owner;
    /* 0x40 */ f32 speed;
    /* 0x44 */ u8 pad_44[0x4];
    /* 0x48 */ struct Particle *child;
} ProjectileTrailImpactVars;

#endif /* PVARS_PROJECTILE_TRAIL_IMPACT_H */
