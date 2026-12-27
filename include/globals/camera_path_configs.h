#ifndef GLOBALS_CAMERA_PATH_CONFIGS_H
#define GLOBALS_CAMERA_PATH_CONFIGS_H
#include "common.h"

/* One entry of g_camera_defs_l01: indexed by config. */
typedef struct CameraPathConfigs {
    /* 0x000 */ u8 pad_000[0x1C];
    /* 0x01C */ void *settings;
} CameraPathConfigs;

#endif
