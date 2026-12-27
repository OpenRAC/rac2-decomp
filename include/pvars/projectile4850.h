#ifndef PVARS_PROJECTILE4850_H
#define PVARS_PROJECTILE4850_H

#include "common.h"

/*
 * Class 4850.
 * Its update: projectile_update_l20.
 */
typedef struct Projectile4850Vars {
    /* 0x00 */ f32 last_position[4];
    /* 0x10 */ f32 velocity[4];
    /* 0x20 */ s32 life;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ f32 scroll;
    /* 0x2C */ f32 radius;
} Projectile4850Vars;

#endif /* PVARS_PROJECTILE4850_H */
