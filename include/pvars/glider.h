#ifndef PVARS_GLIDER_H
#define PVARS_GLIDER_H

#include "common.h"

/*
 * Class 3675 (MOBY_CLASS_GLIDER_2).
 * Its update: glider_update.
 */
typedef struct GliderVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 cuboid_index;
    /* 0x08 */ s32 cuboid;
    /* 0x0C */ u8 pad_0C[0x4];
} GliderVars;

typedef char GliderVarsSizeCheck[(sizeof(GliderVars) == 0x10) ? 1 : -1];

#endif /* PVARS_GLIDER_H */
