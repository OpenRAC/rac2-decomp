#ifndef GLOBALS_SHOOTER_MOTION_DEFAULTS_H
#define GLOBALS_SHOOTER_MOTION_DEFAULTS_H
#include "common.h"

/* The record of g_shooter_motion_defaults: MotionDefaults speeds in shooter_init. */
typedef struct ShooterMotionDefaults {
    /* 0x000 */ f32 walk_speed;
    /* 0x004 */ f32 run_speed;
    /* 0x008 */ f32 strafe_speed;
    /* 0x00C */ f32 back_speed;
    /* 0x010 */ f32 turn_rate;
    /* 0x014 */ f32 aim_rate;
    /* 0x018 */ f32 turn_speed;
} ShooterMotionDefaults;

#endif
