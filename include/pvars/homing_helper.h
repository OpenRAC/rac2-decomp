#ifndef PVARS_HOMING_HELPER_H
#define PVARS_HOMING_HELPER_H

#include "common.h"

/*
 * Class 3969.
 * Its update: homing_helper_update.
 */
typedef struct HomingHelperVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 side[4];
    /* 0x20 */ f32 normal[4];
    /* 0x30 */ f32 drift[4];
    /* 0x40 */ f32 velocity[4];
    /* 0x50 */ void *target_slot;
    /* 0x54 */ s32 mode;
    /* 0x58 */ s32 frames;
    /* 0x5C */ f32 speed;
} HomingHelperVars;

#endif /* PVARS_HOMING_HELPER_H */
