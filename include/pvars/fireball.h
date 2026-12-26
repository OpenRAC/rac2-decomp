#ifndef PVARS_FIREBALL_H
#define PVARS_FIREBALL_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 3998.
 * Its update: fireball_update.
 */
typedef struct FireballVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 velocity[4];
    /* 0x20 */ s32 frames_left;
    /* 0x24 */ struct Moby *owner;
    /* 0x28 */ s16 life;
    /* 0x2A */ s16 bounces;
    /* 0x2C */ f32 life_step;
    /* 0x30 */ f32 damage;
} FireballVars;

#endif /* PVARS_FIREBALL_H */
