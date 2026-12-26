#ifndef GLOBALS_TARGET_LOCK_AIM_ANGLES_H
#define GLOBALS_TARGET_LOCK_AIM_ANGLES_H
#include "common.h"

/* The record of g_target_lock_aim_angles: yaw pitch lock on. */
typedef struct TargetLockAimAngles {
    /* 0x000 */ u8 pad_000[0x60];
    /* 0x060 */ f32 pitch;
    /* 0x064 */ f32 unk_064;
    /* 0x068 */ f32 yaw;
} TargetLockAimAngles;

#endif
