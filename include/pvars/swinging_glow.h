#ifndef PVARS_SWINGING_GLOW_H
#define PVARS_SWINGING_GLOW_H

#include "common.h"

/*
 * Class 2791.
 * Its update: swinging_glow_update.
 */
typedef struct SwingingGlowVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 cuboid_index;
    /* 0x10 */ void *unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 glow;
    /* 0x1C */ s32 unk_1C;
} SwingingGlowVars;

typedef char SwingingGlowVarsSizeCheck[(sizeof(SwingingGlowVars) == 0x20) ? 1 : -1];

#endif /* PVARS_SWINGING_GLOW_H */
