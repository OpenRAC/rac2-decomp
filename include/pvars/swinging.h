#ifndef PVARS_SWINGING_H
#define PVARS_SWINGING_H

#include "common.h"

/*
 * Class 3288.
 * Its update: swinging_update.
 */
typedef struct SwingingVars {
    /* 0x00 */ f32 goal_angle;
    /* 0x04 */ f32 turn_velocity;
    /* 0x08 */ f32 start_angle;
    /* 0x0C */ u8 pad_0C[0x4];
} SwingingVars;

typedef char SwingingVarsSizeCheck[(sizeof(SwingingVars) == 0x10) ? 1 : -1];

#endif /* PVARS_SWINGING_H */
