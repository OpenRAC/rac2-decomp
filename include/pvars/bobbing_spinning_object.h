#ifndef PVARS_BOBBING_SPINNING_OBJECT_H
#define PVARS_BOBBING_SPINNING_OBJECT_H

#include "common.h"

/*
 * Class 2223.
 * Its update: UpdateBobbingSpinningObject.
 */
typedef struct BobbingSpinningObjectVars {
    /* 0x00 */ f32 phase;
    /* 0x04 */ f32 bob_offset;
    /* 0x08 */ f32 sway_phase;
    /* 0x0C */ f32 tilt_phase;
    /* 0x10 */ f32 rise;
    /* 0x14 */ s32 step;
    /* 0x18 */ s32 step_time;
    /* 0x1C */ f32 base_z;
    /* 0x20 */ f32 min_rise;
    /* 0x24 */ f32 max_rise;
    /* 0x28 */ f32 min_wait;
    /* 0x2C */ f32 max_wait;
    /* 0x30 */ f32 rise_time;
    /* 0x34 */ f32 fall_time;
    /* 0x38 */ f32 spin_speed;
    /* 0x3C */ s32 sound;
    /* 0x40 */ s32 stopped;
    /* 0x44 */ u8 pad_44[0x4C];
} BobbingSpinningObjectVars;

typedef char BobbingSpinningObjectVarsSizeCheck[(sizeof(BobbingSpinningObjectVars) == 0x90) ? 1 : -1];

#endif /* PVARS_BOBBING_SPINNING_OBJECT_H */
