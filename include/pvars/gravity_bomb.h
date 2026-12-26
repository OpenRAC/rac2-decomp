#ifndef PVARS_GRAVITY_BOMB_H
#define PVARS_GRAVITY_BOMB_H

#include "common.h"

/*
 * Class 3300.
 * Its update: gravity_bomb_projectile_update.
 */
typedef struct GravityBombVars {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ f32 roll_speed;
    /* 0x14 */ f32 pitch_speed;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 timer[4];
    /* 0x30 */ s32 owner;
    /* 0x34 */ s32 effect_slot;
} GravityBombVars;

#endif /* PVARS_GRAVITY_BOMB_H */
