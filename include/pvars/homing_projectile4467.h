#ifndef PVARS_HOMING_PROJECTILE4467_H
#define PVARS_HOMING_PROJECTILE4467_H

#include "common.h"

/*
 * Classes 4467, 4824.
 * Its update: homing_projectile_update_l05.
 */
typedef struct HomingProjectile4467Vars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 life;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ void *owner;
    /* 0x24 */ s32 is_fast;
    /* 0x28 */ s32 frames_left;
} HomingProjectile4467Vars;

#endif /* PVARS_HOMING_PROJECTILE4467_H */
