#ifndef PVARS_MOVING_EFFECT_H
#define PVARS_MOVING_EFFECT_H

#include "common.h"

/*
 * Class 2473.
 * Its update: UpdateMovingEffectState.
 */
typedef struct MovingEffectVars {
    /* 0x00 */ f32 offset[4];
    /* 0x10 */ u8 pad_10[0x10];
    /* 0x20 */ f32 velocity[4];
    /* 0x30 */ u8 pad_30[0x4];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 pad_38[0x8];
    /* 0x40 */ s32 kind;
    /* 0x44 */ s32 owner_class;
    /* 0x48 */ u8 pad_48[0x4];
    /* 0x4C */ f32 radius;
    /* 0x50 */ s32 effect_slot;
    /* 0x54 */ s32 delay;
    /* 0x58 */ s32 trail_count;
    /* 0x5C */ s32 light_index;
} MovingEffectVars;

#endif /* PVARS_MOVING_EFFECT_H */
