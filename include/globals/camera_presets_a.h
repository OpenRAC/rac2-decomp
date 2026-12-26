#ifndef GLOBALS_CAMERA_PRESETS_A_H
#define GLOBALS_CAMERA_PRESETS_A_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_camera_presets_a, g_camera_presets_b: CameraPreset array. */
typedef struct CameraPresetsA {
    /* 0x000 */ VecQuad rotation;
    /* 0x010 */ f32 unk_010[2];
    /* 0x018 */ f32 fov;
    /* 0x01C */ f32 unk_01C;
} CameraPresetsA;

#endif
