#ifndef PVARS_TIMED_GROUND_ACTOR_H
#define PVARS_TIMED_GROUND_ACTOR_H

#include "common.h"

/* Moby.state */
enum TimedGroundActorState {
    TIMED_GROUND_ACTOR_IS_THROWN = 1, /* and grows */
    TIMED_GROUND_ACTOR_LANDS = 2,
    TIMED_GROUND_ACTOR_WALKS = 3, /* the hero steers it */
    TIMED_GROUND_ACTOR_FALLS = 4,
    TIMED_GROUND_ACTOR_EXPLODES = 5,
    TIMED_GROUND_ACTOR_HAS_EXPLODED = 6, /* the camera stays for a moment */
    TIMED_GROUND_ACTOR_IS_STOPPED = 7,
    TIMED_GROUND_ACTOR_IS_REMOVED = 8,
    TIMED_GROUND_ACTOR_STARTS_TO_EXPLODE = 9
};

/*
 * Class 3705 (MOBY_CLASS_TURRET_SPIDER_BOT).
 * Its update: UpdateTimedGroundActor.
 */
typedef struct TimedGroundActorVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 up[4];
    /* 0x20 */ f32 goal_up[4];
    /* 0x30 */ f32 destination[4];
    /* 0x40 */ f32 normal[4];
    /* 0x50 */ f32 stick_y;
    /* 0x54 */ f32 stick_x;
    /* 0x58 */ f32 radius_58;
    /* 0x5C */ u8 pad_5C[0x4];
    /* 0x60 */ s32 timer;
    /* 0x64 */ f32 radius_64;
    /* 0x68 */ s32 keeps_alive;
    /* 0x6C */ s32 first_light;
    /* 0x70 */ s32 second_light;
    /* 0x74 */ s32 third_light;
    /* 0x78 */ s32 has_hit;
    /* 0x7C */ f32 charge;
} TimedGroundActorVars;

#endif /* PVARS_TIMED_GROUND_ACTOR_H */
