#ifndef PVARS_MIRRORED_FRAGMENT_H
#define PVARS_MIRRORED_FRAGMENT_H

#include "common.h"

struct Moby;

/*
 * Class 401.
 * Its update: mirrored_fragment_update.
 */
typedef struct MirroredFragmentVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 direction[4];
    /* 0x20 */ f32 velocity[4];
    /* 0x30 */ f32 spin_x;
    /* 0x34 */ f32 spin_y;
    /* 0x38 */ f32 spin_z;
    /* 0x3C */ struct Moby *tracked;
    /* 0x40 */ s32 frames_left;
} MirroredFragmentVars;

#endif /* PVARS_MIRRORED_FRAGMENT_H */
