#ifndef STRUCTS_FLIGHT_MOTION_H
#define STRUCTS_FLIGHT_MOTION_H

#include "structs/moby.h"

/* FlightMotion.state: what the flyer does. follower_load_tuning_for_state gives each its speed. */
enum FlightState {
    FLIGHT_WANDER = 1,
    FLIGHT_PATH = 2,
    FLIGHT_APPROACH = 4, /* flies to a point in front of the target */
    FLIGHT_CIRCLE = 5,
    FLIGHT_GET_BEHIND = 7, /* flies to a point behind the target */
    FLIGHT_BESIDE = 8, /* stays next to the target and turns round it */
    FLIGHT_LEAVE = 9
};

/*
 * How a ship or another flyer moves in the space levels. moby_get_flight_motion gives it:
 * it is block 5 of the moby's private data.
 */
typedef struct FlightMotion {
    /* 0x000 */ f32 formation_offset[4]; /* from the leader */
    /* 0x010 */ Moby *leader; /* 0: it flies alone */
    /* 0x014 */ s32 is_leader; /* of a group that has members */
    /* 0x018 */ s32 member_count; /* of the leader; -1: it leads no group */
    /* 0x01C */ s32 group_id;
    /* 0x020 */ s32 formation_place; /* 1: the first behind the leader */
    /* 0x024 */ u8 pad_024[0xC];
    /* 0x030 */ f32 rot[4]; /* bank, pitch, yaw */
    /* 0x040 */ f32 smooth_rot[4]; /* a quaternion */
    /* 0x050 */ u8 pad_050[0x10];
    /* 0x060 */ f32 goal[4]; /* where it flies to */
    /* 0x070 */ f32 side_offset[4]; /* added to the goal, in the axes of the target */
    /* 0x080 */ f32 to_goal[4];
    /* 0x090 */ f32 velocity[4];
    /* 0x0A0 */ f32 last_velocity[4];
    /* 0x0B0 */ f32 last_position[4];
    /* 0x0C0 */ f32 acceleration[4];
    /* 0x0D0 */ f32 hit_normal[4]; /* of the wall that it flew into */
    /* 0x0E0 */ u8 pad_0E0[0x18];
    /* 0x0F8 */ s32 unk_0F8;
    /* 0x0FC */ s32 has_side_offset;
    /* 0x100 */ u32 state; /* enum FlightState */
    /* 0x104 */ s32 sees_target; /* the target is in front of it, and nothing is between them */
    /* 0x108 */ s32 is_on_screen; /* near the target and in view: it flies slower */
    /* 0x10C */ s32 unk_10C;
    /* 0x110 */ s32 is_active;
    /* 0x114 */ s32 kind; /* 5: it goes behind the target first */
    /* 0x118 */ s32 is_attacking; /* counted in the challenge state */
    /* 0x11C */ s32 wants_side_offset;
    /* 0x120 */ Moby *target;
    /* 0x124 */ f32 speed;
    /* 0x128 */ u8 pad_128[0x8];
    /* 0x130 */ s32 state_timer;
    /* 0x134 */ f32 circle_angle;
    /* 0x138 */ u8 pad_138[0x8];
    /* 0x140 */ f32 circle_direction; /* 1 or -1 */
    /* 0x144 */ f32 circle_radius;
    /* 0x148 */ s32 max_health;
    /* 0x14C */ s32 shows_marker; /* on the HUD */
    /* 0x150 */ s32 marker_value;
    /* 0x154 */ f32 *path_speed; /* 0: the usual speed */
    /* 0x158 */ s32 has_big_marker;
    /* 0x15C */ s32 wall_hits; /* it bounces after 7 */
} FlightMotion;

#endif /* STRUCTS_FLIGHT_MOTION_H */
