#ifndef GLOBALS_WATER_CAMERA_H
#define GLOBALS_WATER_CAMERA_H
#include "common.h"

/* The record of g_view_params_l04: WaterCamera tan_half. */
typedef struct WaterCamera {
    /* 0x000 */ u8 pad_000[0xB0];
    /* 0x0B0 */ f32 tangent;
} WaterCamera;

#endif
