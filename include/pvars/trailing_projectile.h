#ifndef PVARS_TRAILING_PROJECTILE_H
#define PVARS_TRAILING_PROJECTILE_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 4497.
 * Its update: trailing_projectile_update.
 */
typedef struct TrailingProjectileVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 frames_left;
    /* 0x1C */ f32 step;
    /* 0x20 */ struct Moby *target;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 spawn_delay;
} TrailingProjectileVars;

#endif /* PVARS_TRAILING_PROJECTILE_H */
