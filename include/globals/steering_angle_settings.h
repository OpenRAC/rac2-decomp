#ifndef GLOBALS_STEERING_ANGLE_SETTINGS_H
#define GLOBALS_STEERING_ANGLE_SETTINGS_H
#include "common.h"

/* The record of g_steering_angle_settings: struct type. */
typedef struct SteeringAngleSettings {
    /* 0x000 */ f32 min_angle;
    /* 0x004 */ u8 pad_004[0x8];
    /* 0x00C */ f32 filtered_x;
    /* 0x010 */ f32 filtered_y;
} SteeringAngleSettings;

#endif
