#ifndef PVARS_FAN_H
#define PVARS_FAN_H

#include "common.h"

/*
 * Class 2478.
 * Its update: fan_update_l17.
 */
typedef struct FanVars {
    /* 0x00 */ f32 limit_y;
    /* 0x04 */ f32 limit_x;
    /* 0x08 */ f32 full_speed;
    /* 0x0C */ f32 speed;
    /* 0x10 */ u8 pad_10[0x20];
} FanVars;

typedef char FanVarsSizeCheck[(sizeof(FanVars) == 0x30) ? 1 : -1];

#endif /* PVARS_FAN_H */
