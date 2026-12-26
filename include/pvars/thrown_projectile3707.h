#ifndef PVARS_THROWN_PROJECTILE3707_H
#define PVARS_THROWN_PROJECTILE3707_H

#include "common.h"

/*
 * Class 3707.
 * Its update: thrown_l11_projectile_update_2.
 */
typedef struct ThrownProjectile3707Vars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ void *owner;
    /* 0x14 */ f32 health;
    /* 0x18 */ f32 damage;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 spin;
    /* 0x24 */ f32 split_height;
} ThrownProjectile3707Vars;

#endif /* PVARS_THROWN_PROJECTILE3707_H */
