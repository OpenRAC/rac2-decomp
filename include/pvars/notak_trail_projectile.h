#ifndef PVARS_NOTAK_TRAIL_PROJECTILE_H
#define PVARS_NOTAK_TRAIL_PROJECTILE_H

#include "common.h"

struct Moby;

/*
 * Class 4069.
 * Its update: trail_projectile_update_l06.
 */
typedef struct NotakTrailProjectileVars {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ u32 life;
    /* 0x3C */ struct Moby *owner;
    /* 0x40 */ f32 distance;
    /* 0x44 */ u8 pad_44[0x4];
    /* 0x48 */ s32 trail_slot;
    /* 0x4C */ s32 sound_slot;
} NotakTrailProjectileVars;

#endif /* PVARS_NOTAK_TRAIL_PROJECTILE_H */
