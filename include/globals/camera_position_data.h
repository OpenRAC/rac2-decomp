#ifndef GLOBALS_CAMERA_POSITION_DATA_H
#define GLOBALS_CAMERA_POSITION_DATA_H
#include "common.h"

/* The record of g_camera_l16_position: the camera of this level + 0x140 (was g_scene_origin_transform). */
typedef struct CameraPositionData {
    /* 0x000 */ f32 position[4];
    /* 0x010 */ u8 pad_010[0x220];
    /* 0x230 */ f32 matrix[16];
} CameraPositionData;

#endif
