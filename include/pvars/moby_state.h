#ifndef PVARS_MOBY_STATE_H
#define PVARS_MOBY_STATE_H

#include "common.h"

/*
 * Class 2681.
 * Its update: moby_state_update.
 */
typedef struct MobyStateVars {
    /* 0x00 */ s32 table_index;
    /* 0x04 */ u8 pad_04[0xC];
    /* 0x10 */ f32 origin[4];
    /* 0x20 */ f32 angle;
    /* 0x24 */ f32 angular_speed;
    /* 0x28 */ s32 counter;
    /* 0x2C */ s32 timer;
    /* 0x30 */ u8 pad_30[0x10];
    /* 0x40 */ s32 flags;
    /* 0x44 */ s32 sound;
    /* 0x48 */ f32 amount;
} MobyStateVars;

#endif /* PVARS_MOBY_STATE_H */
