#ifndef STRUCTS_ORBIT_SPARK_H
#define STRUCTS_ORBIT_SPARK_H

#include "structs/moby.h"

/*
 * A spark that flies from a weapon to its target and wobbles on the way.
 * spark_spawn_targeted and spark_spawn_orbiting_record fill it.
 */
typedef struct OrbitSpark {
    /* 0x00 */ f32 target_wobble[4]; /* added to the path, from the angles below */
    /* 0x10 */ f32 start_wobble[4];
    /* 0x20 */ f32 start[4];
    /* 0x30 */ f32 end[4]; /* above the target's middle */
    /* 0x40 */ f32 angle_a[3];
    /* 0x4C */ f32 turn_a[3]; /* added each frame */
    /* 0x58 */ f32 radius_a[3];
    /* 0x64 */ f32 angle_b[3];
    /* 0x70 */ f32 turn_b[3];
    /* 0x7C */ f32 radius_b[3];
    /* 0x88 */ s32 linger; /* frames that it stays after it arrives */
    /* 0x8C */ Moby *owner; /* 0: the slot is free */
    /* 0x90 */ Moby *target;
    /* 0x94 */ s32 time_left;
    /* 0x98 */ s32 flight_time;
    /* 0x9C */ s32 has_arrived;
} OrbitSpark;

#endif /* STRUCTS_ORBIT_SPARK_H */
