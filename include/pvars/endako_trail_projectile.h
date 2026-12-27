#ifndef PVARS_ENDAKO_TRAIL_PROJECTILE_H
#define PVARS_ENDAKO_TRAIL_PROJECTILE_H

#include "common.h"

/*
 * Class 2562.
 * Its update: trail_projectile_update_l03.
 */
typedef struct EndakoTrailProjectileVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 velocity[4];
    /* 0x20 */ f32 hit_point[4];
    /* 0x30 */ s32 timer;
    /* 0x34 */ f32 speed;
    /* 0x38 */ s32 damage;
} EndakoTrailProjectileVars;

#endif /* PVARS_ENDAKO_TRAIL_PROJECTILE_H */
