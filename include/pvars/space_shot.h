#ifndef PVARS_SPACE_SHOT_H
#define PVARS_SPACE_SHOT_H

#include "common.h"

struct Moby;

/*
 * Classes 2420, 4449.
 * Its update: space_shot_home_and_trail.
 */
typedef struct SpaceShotVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ struct Moby *target;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ s32 timer;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ void *unk_20;
    /* 0x24 */ s32 unk_24;
} SpaceShotVars;

#endif /* PVARS_SPACE_SHOT_H */
