#ifndef PVARS_RIBBON_TRAIL_POINTS_H
#define PVARS_RIBBON_TRAIL_POINTS_H

#include "common.h"

/*
 * Class 3808.
 * Its update: UpdateRibbonTrailPoints.
 */
typedef struct RibbonTrailPointsVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 pad_28[0x4];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
} RibbonTrailPointsVars;

typedef char RibbonTrailPointsVarsSizeCheck[(sizeof(RibbonTrailPointsVars) == 0x40) ? 1 : -1];

#endif /* PVARS_RIBBON_TRAIL_POINTS_H */
