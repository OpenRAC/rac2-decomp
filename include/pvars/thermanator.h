#ifndef PVARS_THERMANATOR_H
#define PVARS_THERMANATOR_H

#include "common.h"

struct Moby;

/*
 * Its update: thermanator_update, thermanator_update_l24.
 */
typedef struct ThermanatorVars {
    /* 0x00 */ f32 unk_00[4];
    /* 0x10 */ f32 endpoint[4];
    /* 0x20 */ f32 normal[4];
    /* 0x30 */ f32 position[4];
    /* 0x40 */ s32 valid;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ f32 smoothed;
    /* 0x4C */ f32 fraction;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ struct Moby *hit;
    /* 0x58 */ s32 countdown;
    /* 0x5C */ s32 reverse;
    /* 0x60 */ s32 disabled;
} ThermanatorVars;

#endif /* PVARS_THERMANATOR_H */
