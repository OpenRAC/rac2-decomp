#ifndef PVARS_LIFT_ARM_TILT_UP_H
#define PVARS_LIFT_ARM_TILT_UP_H

#include "common.h"

/*
 * Class 3479.
 * Its update: lift_arm_tilt_up_update.
 */
typedef struct LiftArmTiltUpVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 turn_velocity;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
} LiftArmTiltUpVars;

typedef char LiftArmTiltUpVarsSizeCheck[(sizeof(LiftArmTiltUpVars) == 0x10) ? 1 : -1];

#endif /* PVARS_LIFT_ARM_TILT_UP_H */
