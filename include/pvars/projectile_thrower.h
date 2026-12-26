#ifndef PVARS_PROJECTILE_THROWER_H
#define PVARS_PROJECTILE_THROWER_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 2078.
 * Its update: UpdateProjectileThrower.
 */
typedef struct ProjectileThrowerVars {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ f32 child_position[4];
    /* 0x50 */ struct Moby *child;
    /* 0x54 */ s32 throw_delay;
    /* 0x58 */ f32 charge;
} ProjectileThrowerVars;

#endif /* PVARS_PROJECTILE_THROWER_H */
