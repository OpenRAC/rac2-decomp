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
    /* 0x08 */ u8 pad_08[0x58];
    /* 0x60 */ f32 center[4];
} SnowfallVars;

typedef char SnowfallVarsSizeCheck[(sizeof(SnowfallVars) == 0x70) ? 1 : -1];

#endif /* PVARS_SNOWFALL_H */
