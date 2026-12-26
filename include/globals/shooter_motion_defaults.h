#ifndef GLOBALS_SHOOTER_MOTION_DEFAULTS_H
#define GLOBALS_SHOOTER_MOTION_DEFAULTS_H
#include "common.h"

/* The record of g_shooter_motion_defaults: MotionDefaults speeds in shooter_init. */
typedef struct ShooterMotionDefaults {
    /* 0x000 */ f32 unk_000;
    /* 0x004 */ f32 unk_004;
    /* 0x008 */ f32 unk_008;
    /* 0x00C */ f32 f_c;
    /* 0x010 */ f32 unk_010;
    /* 0x014 */ f32 unk_014;
    /* 0x018 */ f32 unk_018;
} ShooterMotionDefaults;

#endif
