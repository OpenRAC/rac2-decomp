#ifndef PVARS_COLLIDING_TRAIL_PROJECTILE_H
#define PVARS_COLLIDING_TRAIL_PROJECTILE_H

#include "common.h"

/*
 * Class 2862.
 * Its update: UpdateCollidingTrailProjectile.
 */
typedef struct CollidingTrailProjectileVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ u8 pad_20[0x30];
    /* 0x50 */ f32 unk_50[4];
    /* 0x60 */ s32 timer;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ u8 pad_6C[0x4];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 unk_7C;
} CollidingTrailProjectileVars;

#endif /* PVARS_COLLIDING_TRAIL_PROJECTILE_H */
