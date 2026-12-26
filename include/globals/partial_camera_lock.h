#ifndef GLOBALS_PARTIAL_CAMERA_LOCK_H
#define GLOBALS_PARTIAL_CAMERA_LOCK_H
#include "common.h"

/* The record of g_partial_camera_lock: PartialCameraLock type. */
typedef struct PartialCameraLock {
    /* 0x000 */ s16 vector[4];
    /* 0x008 */ s32 active;
} PartialCameraLock;

#endif
