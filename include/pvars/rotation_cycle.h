#ifndef PVARS_ROTATION_CYCLE_H
#define PVARS_ROTATION_CYCLE_H

#include "common.h"

/*
 * Class 4428.
 * Its update: rotation_cycle_update.
 */
typedef struct RotationCycleVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 timer_14;
    /* 0x18 */ f32 timer_18;
    /* 0x1C */ f32 first_rate;
    /* 0x20 */ f32 second_rate;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ f32 saved_angle;
    /* 0x2C */ u8 pad_2C[0x4];
} RotationCycleVars;

typedef char RotationCycleVarsSizeCheck[(sizeof(RotationCycleVars) == 0x30) ? 1 : -1];

#endif /* PVARS_ROTATION_CYCLE_H */
