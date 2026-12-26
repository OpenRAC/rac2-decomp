#ifndef STRUCTS_MOBY_MOTION_H
#define STRUCTS_MOBY_MOTION_H

#include "common.h"

/* From rac1-decomp (include/structs/moby_motion.h, GPL-3.0): only what the code here uses. */

/* How a moby walks to a place (MobySteerToward, walk_moby_to_place). All speeds are per frame. */
typedef struct MobyWalk {
    s32 radius; /* 0x00 of the ball it is for collisions, in 1024ths */
    f32 height; /* 0x04 of the middle of that ball */
    f32 max_step_down; /* 0x08 */
    f32 max_step_up; /* 0x0C */
    f32 speed; /* 0x10 */
    f32 turn_velocity; /* 0x14 */
    f32 fall_speed; /* 0x18 below 0 is down */
    f32 acceleration; /* 0x1C */
    f32 braking; /* 0x20 this part of the speed goes each frame when it is near */
    f32 max_speed; /* 0x24 */
    f32 walk_angle; /* 0x28 it walks when it faces the place within this, the straighter the faster */
    f32 arrive_distance; /* 0x2C nearer than this: WALK_ARRIVED */
    f32 pos_height; /* 0x30 of Moby.pos above the ground */
    f32 pad_34; /* 0x34 */
    s32 flags; /* 0x38 */
    f32 turn_accel; /* 0x3C as the arguments of MobySpringTurn */
    f32 turn_damping; /* 0x40 */
    f32 turn_max; /* 0x44 */
    s32 walk_timer; /* 0x48 it walks on for so many frames when it faces away */
    f32 walk_yaw; /* 0x4C the way it walks with WALK_BY_YAW */
} MobyWalk;

#endif /* STRUCTS_MOBY_MOTION_H */
