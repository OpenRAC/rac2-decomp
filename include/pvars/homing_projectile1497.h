#ifndef PVARS_HOMING_PROJECTILE1497_H
#define PVARS_HOMING_PROJECTILE1497_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Classes 1497 (MOBY_CLASS_SEEKER_PROJECTILE), 3329.
 * Its update: UpdateHomingProjectile.
 */
typedef struct HomingProjectile1497Vars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ struct Moby *target;
    /* 0x18 */ s16 lifetime_ticks;
    /* 0x1A */ s16 random_seed;
    /* 0x1C */ s32 is_dying;
    /* 0x20 */ f32 swirl_phase;
    /* 0x24 */ f32 swirl_x;
    /* 0x28 */ s32 swirl_y;
    /* 0x2C */ s32 swirl_z;
    /* 0x30 */ s32 turn_speed;
    /* 0x34 */ f32 life_step;
    /* 0x38 */ s32 trail_color;
    /* 0x3C */ s32 trail_frames;
    /* 0x40 */ f32 drift[4];
    /* 0x50 */ f32 glow;
    /* 0x54 */ s16 timer_54;
    /* 0x56 */ s16 timer_56;
    /* 0x58 */ s32 side_speed;
    /* 0x5C */ s32 sound;
    /* 0x60 */ u8 pad_60[0x10];
    /* 0x70 */ s32 effect_slot;
    /* 0x74 */ struct Moby *preset_target;
    /* 0x78 */ s32 mode;
    /* 0x7C */ f32 side_offset;
} HomingProjectile1497Vars;

#endif /* PVARS_HOMING_PROJECTILE1497_H */
