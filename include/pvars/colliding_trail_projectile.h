#ifndef PVARS_COLLIDING_TRAIL_PROJECTILE_H
#define PVARS_COLLIDING_TRAIL_PROJECTILE_H

#include "common.h"

/*
 * Class 2862.
 * Its update: UpdateCollidingTrailProjectile.
 */
typedef struct CollidingTrailProjectileVars {
    /* 0x00 */ f32 velocity_x;
    /* 0x04 */ f32 velocity_y;
    /* 0x08 */ f32 velocity_z;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 trail[4];
    /* 0x20 */ u8 pad_20[0x30];
    /* 0x50 */ f32 hit_normal[4];
    /* 0x60 */ s32 timer;
    /* 0x64 */ f32 spin;
    /* 0x68 */ f32 spin_speed;
    /* 0x6C */ s32 frames_left;
    /* 0x70 */ s32 save_index;
    /* 0x74 */ s32 save_record;
    /* 0x78 */ s32 effect_slot;
    /* 0x7C */ s32 has_hit;
} CollidingTrailProjectileVars;

#endif /* PVARS_COLLIDING_TRAIL_PROJECTILE_H */
