#ifndef PVARS_HOMING_MISSILE_H
#define PVARS_HOMING_MISSILE_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 3070.
 * Its update: UpdateHomingMissile.
 */
typedef struct HomingMissileVars {
    /* 0x00 */ s32 ribbon; /* which of the ribbons in the data of the weapon: its trail */
    /* 0x04 */ f32 spin_x; /* angles that make its size wobble */
    /* 0x08 */ f32 spin_y;
    /* 0x0C */ f32 spin_z;
    /* 0x10 */ s32 trail_length; /* points in the ribbon, up to 40 */
    /* 0x14 */ s32 slot_index; /* the weapon that shot it, for level_get_slot_body */
    /* 0x18 */ s32 slot_class;
    /* 0x1C */ struct Moby *target;
    /* 0x20 */ f32 velocity[4]; /* w: the speed */
    /* 0x30 */ f32 range;
    /* 0x34 */ s32 effect_slot;
    /* 0x38 */ s32 timer;
    /* 0x3C */ f32 timer_step; /* 1 / timer at the start */
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 roll_speed;
    /* 0x48 */ f32 pitch_speed;
    /* 0x4C */ f32 yaw_speed;
} HomingMissileVars;

#endif /* PVARS_HOMING_MISSILE_H */
