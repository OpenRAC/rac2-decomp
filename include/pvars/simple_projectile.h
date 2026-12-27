#ifndef PVARS_SIMPLE_PROJECTILE_H
#define PVARS_SIMPLE_PROJECTILE_H

#include "common.h"

struct Moby;

/*
 * A plain shot.
 * Its function: projectile_create.
 */
typedef struct SimpleProjectileVars {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ u8 pad_10[0x10];
    /* 0x20 */ f32 to_target[4];
    /* 0x30 */ s32 effect_slot;
    /* 0x34 */ s32 owner;
} SimpleProjectileVars;

#endif /* PVARS_SIMPLE_PROJECTILE_H */
