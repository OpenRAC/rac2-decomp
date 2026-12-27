#ifndef PVARS_ROCKET_TRAIL_H
#define PVARS_ROCKET_TRAIL_H

#include "common.h"

struct Moby;

/*
 * A rocket: the trail behind it.
 * Its function: rocket_draw_trail.
 */
typedef struct RocketTrailVars {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ s32 trail_position;
    /* 0x34 */ u8 pad_34[0x8];
    /* 0x3C */ s32 trail_index;
    /* 0x40 */ u8 pad_40[0x10];
    /* 0x50 */ s32 trail_slot;
    /* 0x54 */ u8 pad_54[0x14];
    /* 0x68 */ s32 has_effect;
    /* 0x6C */ s32 effect_slot;
} RocketTrailVars;

#endif /* PVARS_ROCKET_TRAIL_H */
