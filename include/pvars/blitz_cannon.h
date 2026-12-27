#ifndef PVARS_BLITZ_CANNON_H
#define PVARS_BLITZ_CANNON_H

#include "common.h"

/*
 * Class 2801 (MOBY_CLASS_BLITZ_CANNON).
 * Its update: UpdateSpreadWeapon.
 */
typedef struct BlitzCannonVars {
    /* 0x00 */ f32 timer;
    /* 0x04 */ s16 cooldown_frames;
    /* 0x06 */ s16 fire_delay;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 arc_frames;              /* the lightning arcs are shown while this is not 0 */
    /* 0x0C */ f32 random_angle;
    /* 0x10 */ f32 muzzle_position[4] __attribute__((aligned(16)));
    /* 0x20 */ f32 unk_20;                  /* 1 / the start value of unk_08 */
    /* 0x24 */ f32 arc_step;                /* 1 / the start value of arc_frames */
    /* 0x28 */ s32 flash_frames;
    /* 0x2C */ f32 flash_step;
    /* 0x30 */ f32 shot_direction[4] __attribute__((aligned(16)));
    /* 0x40 */ s32 strong_shake;
    /* 0x44 */ s32 ring_frames;
    /* 0x48 */ f32 ring_step;
    /* 0x4C */ s32 anim_frames;
    /* 0x50 */ s32 rumble_handle;
} BlitzCannonVars;

#endif /* PVARS_BLITZ_CANNON_H */
