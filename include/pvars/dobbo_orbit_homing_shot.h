#ifndef PVARS_DOBBO_ORBIT_HOMING_SHOT_H
#define PVARS_DOBBO_ORBIT_HOMING_SHOT_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 4495.
 * Its update: homing_l22_shot_update, homing_l23_shot_update.
 */
typedef struct DobboOrbitHomingShotVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 owner;
    /* 0x14 */ s32 timer;
    /* 0x18 */ struct Moby *target_18;
    /* 0x1C */ f32 speed;
    /* 0x20 */ s32 turn_speed;
    /* 0x24 */ s32 color;
    /* 0x28 */ u8 track_flag;
    /* 0x29 */ u8 chase_flag;
    /* 0x2A */ u8 pad_2A[0x2];
    /* 0x2C */ struct Moby *target_2C;
    /* 0x30 */ f32 direction[4];
} DobboOrbitHomingShotVars;

#endif /* PVARS_DOBBO_ORBIT_HOMING_SHOT_H */
