#ifndef PVARS_FLYING_PROJECTILE_H
#define PVARS_FLYING_PROJECTILE_H

#include "common.h"

struct Moby;

/*
 * Class 3751.
 * Its update: flying_projectile_update.
 */
typedef struct FlyingProjectileVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ struct Moby *owner;
    /* 0x14 */ f32 damage;
    /* 0x18 */ u8 pad_18[0xC];
    /* 0x24 */ s32 frames;
} FlyingProjectileVars;

#endif /* PVARS_FLYING_PROJECTILE_H */
