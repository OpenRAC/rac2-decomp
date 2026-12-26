#ifndef PVARS_SNOWFALL_H
#define PVARS_SNOWFALL_H

#include "common.h"

/*
 * Class 4844.
 * Its update: snowfall_update.
 */
typedef struct SnowfallVars {
    /* 0x00 */ f32 drift_speed;
    /* 0x04 */ f32 fall_speed;
    /* 0x08 */ s32 enabled;
    /* 0x0C */ f32 scale;
    /* 0x10 */ s32 group;
    /* 0x14 */ u8 pad_14[0x1C];
    /* 0x30 */ f32 axis_a[4];
    /* 0x40 */ f32 axis_b[4];
    /* 0x50 */ f32 origin[4];
    /* 0x60 */ f32 center[4];
} SnowfallVars;

typedef char SnowfallVarsSizeCheck[(sizeof(SnowfallVars) == 0x70) ? 1 : -1];

#endif /* PVARS_SNOWFALL_H */
