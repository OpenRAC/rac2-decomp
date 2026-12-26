#ifndef GLOBALS_CAMERA_STATE_DATA_H
#define GLOBALS_CAMERA_STATE_DATA_H
#include "common.h"

/* The record of g_camera_l04_state: the camera of this level: 0x140 before its position (was g_hero_l04_state). */
typedef struct CameraStateData {
    /* 0x000 */ u8 pad_000[0x148];
    /* 0x148 */ f32 unk_148;
    /* 0x14C */ u8 pad_14C[0x138];
    /* 0x284 */ char *target;
    /* 0x288 */ s32 timer;
    /* 0x28C */ u8 pad_28C[0x174];
    /* 0x400 */ s32 unk_400;
} CameraStateData;

#endif
