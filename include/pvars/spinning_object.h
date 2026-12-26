#ifndef PVARS_SPINNING_OBJECT_H
#define PVARS_SPINNING_OBJECT_H

#include "common.h"

/*
 * Class 280.
 * Its update: follow_player_update.
 */
typedef struct SpinningObjectVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 linked_moby;
    /* 0x08 */ f32 radius;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 last_position[4];
    /* 0x20 */ f32 rotation[4];
    /* 0x30 */ f32 roll_speed;
    /* 0x34 */ f32 roll;
    /* 0x38 */ f32 ground_pitch;
    /* 0x3C */ s32 hop_delay;
    /* 0x40 */ f32 swing_speed;
    /* 0x44 */ f32 ground;
    /* 0x48 */ f32 bounce_speed;
    /* 0x4C */ f32 grow;
    /* 0x50 */ s32 grow_speed;
    /* 0x54 */ u8 pad_54[0x4];
    /* 0x58 */ s32 line_kind;
    /* 0x5C */ u8 pad_5C[0x4];
} SpinningObjectVars;

typedef char SpinningObjectVarsSizeCheck[(sizeof(SpinningObjectVars) == 0x60) ? 1 : -1];

#endif /* PVARS_SPINNING_OBJECT_H */
