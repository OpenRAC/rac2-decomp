#ifndef PVARS_SWINGING_GLOW_H
#define PVARS_SWINGING_GLOW_H

#include "common.h"

struct Moby;

/*
 * Class 2791.
 * Its update: swinging_glow_update.
 */
typedef struct SwingingGlowVars {
    /* 0x00 */ s32 linked_moby;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 swings_back;
    /* 0x0C */ s32 cuboid_index;
    /* 0x10 */ struct Moby *pivot_moby;
    /* 0x14 */ s32 glow_frames;
    /* 0x18 */ s32 glow;
    /* 0x1C */ s32 glow_percent;
} SwingingGlowVars;

typedef char SwingingGlowVarsSizeCheck[(sizeof(SwingingGlowVars) == 0x20) ? 1 : -1];

#endif /* PVARS_SWINGING_GLOW_H */
