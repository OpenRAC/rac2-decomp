#ifndef PVARS_YEEDIL_HOMING_SHOT_H
#define PVARS_YEEDIL_HOMING_SHOT_H

#include "common.h"

/*
 * Class 4855.
 * Its update: homing_l20_shot_update.
 */
typedef struct YeedilHomingShotVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 direction[4];
    /* 0x20 */ f32 power;
    /* 0x24 */ f32 angle;
    /* 0x28 */ f32 speed;
    /* 0x2C */ u8 pad_2C[0x4];
    /* 0x30 */ f32 homing;
    /* 0x34 */ f32 homing_step;
} YeedilHomingShotVars;

#endif /* PVARS_YEEDIL_HOMING_SHOT_H */
