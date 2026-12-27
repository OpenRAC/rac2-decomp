#ifndef PVARS_SPACE_SHOT_H
#define PVARS_SPACE_SHOT_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Classes 2420, 4449.
 * Its update: space_shot_home_and_trail.
 */
typedef struct SpaceShotVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x8];
    /* 0x10 */ struct Moby *target;
    /* 0x14 */ f32 turn_velocity;
    /* 0x18 */ s32 timer;
    /* 0x1C */ f32 step;
    /* 0x20 */ struct Moby *owner;
    /* 0x24 */ s32 is_large;
} SpaceShotVars;

#endif /* PVARS_SPACE_SHOT_H */
