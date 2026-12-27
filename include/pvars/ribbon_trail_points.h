#ifndef PVARS_RIBBON_TRAIL_POINTS_H
#define PVARS_RIBBON_TRAIL_POINTS_H

#include "common.h"

/*
 * Class 3808.
 * Its update: UpdateRibbonTrailPoints.
 */
typedef struct RibbonTrailPointsVars {
    /* 0x00 */ f32 position[4];
    /* 0x10 */ f32 last_position[4];
    /* 0x20 */ f32 radius;
    /* 0x24 */ s32 light;
    /* 0x28 */ u8 pad_28[0x4];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 path;
    /* 0x38 */ s32 row;
    /* 0x3C */ s32 is_done;
} RibbonTrailPointsVars;

typedef char RibbonTrailPointsVarsSizeCheck[(sizeof(RibbonTrailPointsVars) == 0x40) ? 1 : -1];

#endif /* PVARS_RIBBON_TRAIL_POINTS_H */
