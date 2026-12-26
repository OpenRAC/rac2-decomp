#ifndef PVARS_WATER_FLOATER_H
#define PVARS_WATER_FLOATER_H

#include "common.h"

/*
 * Classes 2706, 2707.
 * Its update: water_floater_update.
 */
typedef struct WaterFloaterVars {
    /* 0x00 */ f32 goal_x;
    /* 0x04 */ f32 goal_y;
    /* 0x08 */ u8 pad_08[0x8];
    /* 0x10 */ f32 velocity[2];
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ f32 tilt_phase;
    /* 0x24 */ f32 turn_phase;
    /* 0x28 */ f32 height_offset;
    /* 0x2C */ u8 pad_2C[0x4];
} WaterFloaterVars;

typedef char WaterFloaterVarsSizeCheck[(sizeof(WaterFloaterVars) == 0x30) ? 1 : -1];

#endif /* PVARS_WATER_FLOATER_H */
