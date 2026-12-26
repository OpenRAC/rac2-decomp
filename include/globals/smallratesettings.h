#ifndef GLOBALS_SMALLRATESETTINGS_H
#define GLOBALS_SMALLRATESETTINGS_H
#include "common.h"

/* The record of g_steering_rate_settings, smallRateSettings. */
typedef struct Smallratesettings {
    /* 0x000 */ f32 low_acceleration;
    /* 0x004 */ f32 high_acceleration;
    /* 0x008 */ f32 low_speed;
    /* 0x00C */ f32 high_speed;
    /* 0x010 */ f32 deceleration;
} Smallratesettings;

#endif
