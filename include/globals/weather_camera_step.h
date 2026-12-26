#ifndef GLOBALS_WEATHER_CAMERA_STEP_H
#define GLOBALS_WEATHER_CAMERA_STEP_H
#include "common.h"
#include "structs/vector.h"

/* The record of g_weather_l01_camera_step: how the camera moved in this frame; the falling particles are moved along with it (was g_falling_l01_part_gravity). */
typedef struct WeatherCameraStep {
    /* 0x000 */ VecQuad vec;
} WeatherCameraStep;

#endif
