#ifndef PVARS_HOMING_PROJECTILE_H
#define PVARS_HOMING_PROJECTILE_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 3962.
 * Its update: homing_l16_projectile_update.
 */
typedef struct HomingProjectileVars {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 velocity_w;
    /* 0x10 */ struct Moby *owner;
    /* 0x14 */ f32 speed;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ f32 size;
    /* 0x24 */ s32 frames;
} HomingProjectileVars;

#endif /* PVARS_HOMING_PROJECTILE_H */
