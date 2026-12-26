#ifndef PVARS_BLITZ_GUN_H
#define PVARS_BLITZ_GUN_H

#include "common.h"

/*
 * Class 1489 (MOBY_CLASS_BLITZ_GUN).
 * Its update: blitz_gun_update.
 */
typedef struct BlitzGunVars {
    /* 0x00 */ f32 cooldown_left;
    /* 0x04 */ s16 flash_frames;
    /* 0x06 */ s16 startup;
    /* 0x08 */ s16 delay;
    /* 0x0A */ s16 cooldown;
    /* 0x0C */ f32 spin;
    /* 0x10 */ f32 muzzle_position[4];
    /* 0x20 */ f32 delay_step;
    /* 0x24 */ f32 cooldown_step;
    /* 0x28 */ f32 spin_2;
    /* 0x2C */ f32 phase;
    /* 0x30 */ f32 aim_direction[4];
    /* 0x40 */ s32 ticks;
    /* 0x44 */ f32 flash_step;
    /* 0x48 */ s32 is_firing;
    /* 0x4C */ s32 rumble;
} BlitzGunVars;

#endif /* PVARS_BLITZ_GUN_H */
