#ifndef PVARS_THROWN_PROJECTILE_H
#define PVARS_THROWN_PROJECTILE_H

#include "common.h"

/*
 * Class 3355.
 * Its update: thrown_projectile_update_l11.
 */
typedef struct ThrownProjectileVars {
    /* 0x00 */ f32 start_velocity[4];
    /* 0x10 */ void *velocity;
    /* 0x14 */ u8 pad_14[0xC];
    /* 0x20 */ f32 direction[4];
    /* 0x30 */ u8 pad_30[0x4];
    /* 0x34 */ f32 speed;
    /* 0x38 */ f32 frames;
    /* 0x3C */ f32 grow;
} ThrownProjectileVars;

#endif /* PVARS_THROWN_PROJECTILE_H */
