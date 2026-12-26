#ifndef PVARS_WALL_ARC_H
#define PVARS_WALL_ARC_H

#include "common.h"

/*
 * Class 3896.
 * Its update: wall_arc_effect_update.
 */
typedef struct WallArcVars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ s32 is_quiet;
    /* 0x08 */ s32 has_light;
    /* 0x0C */ u8 pad_0C[0x4];
} WallArcVars;

typedef char WallArcVarsSizeCheck[(sizeof(WallArcVars) == 0x10) ? 1 : -1];

#endif /* PVARS_WALL_ARC_H */
