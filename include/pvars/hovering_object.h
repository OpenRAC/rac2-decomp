#ifndef PVARS_HOVERING_OBJECT_H
#define PVARS_HOVERING_OBJECT_H

#include "common.h"

/*
 * Class 4697.
 * Its update: hovering_object_update.
 */
typedef struct HoveringObjectVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 fall_speed;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 angle;
    /* 0x14 */ f32 angle_2;
    /* 0x18 */ f32 spin_speed_a;
    /* 0x1C */ f32 spin_speed_b;
    /* 0x20 */ f32 origin[4];
    /* 0x30 */ f32 tilt_speed_x;
    /* 0x34 */ f32 tilt_speed_y;
    /* 0x38 */ u8 pad_38[0x4];
    /* 0x3C */ s16 is_blocked;
    /* 0x3E */ s16 hero_on_top;
    /* 0x40 */ s32 is_counted;
    /* 0x44 */ s32 is_idle;
    /* 0x48 */ s16 turn_delay;
    /* 0x4A */ s16 timer;
    /* 0x4C */ f32 turn_speed;
    /* 0x50 */ s32 area;
    /* 0x54 */ u8 pad_54[0xC];
} HoveringObjectVars;

typedef char HoveringObjectVarsSizeCheck[(sizeof(HoveringObjectVars) == 0x60) ? 1 : -1];

#endif /* PVARS_HOVERING_OBJECT_H */
