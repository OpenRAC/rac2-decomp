#ifndef PVARS_GUIDED_ROCKET_H
#define PVARS_GUIDED_ROCKET_H

#include "common.h"

struct Moby;

/*
 * Class 2170.
 * Its update: guided_rocket_update.
 */
typedef struct GuidedRocketVars {
    /* 0x00 */ f32 direction[4];
    /* 0x10 */ s16 timer;
    /* 0x12 */ s16 frames;
    /* 0x14 */ struct Moby *target_moby;
    /* 0x18 */ s16 timer_18;
    /* 0x1A */ s16 is_controlled;
    /* 0x1C */ f32 boost;
    /* 0x20 */ f32 fraction;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ f32 angle_28;
    /* 0x2C */ s16 bounces;
    /* 0x2E */ u8 pad_2E[0x2];
    /* 0x30 */ s32 trail_index;
    /* 0x34 */ s16 wants_target;
    /* 0x36 */ s16 has_aim_point;
    /* 0x38 */ s32 sound;
    /* 0x3C */ s32 slot_handle;
    /* 0x40 */ f32 aim_point[4];
    /* 0x50 */ s32 key;
    /* 0x54 */ s32 trail_length;
    /* 0x58 */ f32 angle_58;
    /* 0x5C */ u8 pad_5C[0x4];
    /* 0x60 */ s32 timer_60;
    /* 0x64 */ f32 spin;
    /* 0x68 */ void *bounces_left;
    /* 0x6C */ s32 effect_slot;
} GuidedRocketVars;

#endif /* PVARS_GUIDED_ROCKET_H */
