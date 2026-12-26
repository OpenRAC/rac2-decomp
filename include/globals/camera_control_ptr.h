#ifndef GLOBALS_CAMERA_CONTROL_PTR_H
#define GLOBALS_CAMERA_CONTROL_PTR_H
#include "common.h"

/* One entry of g_camera_control_ptr: mode field. */
typedef struct CameraControlPtr {
    /* 0x000 */ u8 pad_000[0x86];
    /* 0x086 */ s16 mode;
} CameraControlPtr;

#endif
