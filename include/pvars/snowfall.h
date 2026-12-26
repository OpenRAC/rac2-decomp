#ifndef PVARS_SNOWFALL_H
#define PVARS_SNOWFALL_H

#include "common.h"

/*
 * Class 4844.
 * Its update: snowfall_update.
 */
typedef struct SnowfallVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 pad_08[0x58];
    /* 0x60 */ f32 unk_60[4];
} SnowfallVars;

typedef char SnowfallVarsSizeCheck[(sizeof(SnowfallVars) == 0x70) ? 1 : -1];

#endif /* PVARS_SNOWFALL_H */
