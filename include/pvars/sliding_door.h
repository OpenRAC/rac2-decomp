#ifndef PVARS_SLIDING_DOOR_H
#define PVARS_SLIDING_DOOR_H

#include "common.h"

/*
 * Class 3680.
 * Its update: sliding_door_update_l09.
 */
typedef struct SlidingDoorVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s32 first_half;
    /* 0x18 */ s32 open_time;
    /* 0x1C */ s32 sound;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 pad_28[0x8];
} SlidingDoorVars;

typedef char SlidingDoorVarsSizeCheck[(sizeof(SlidingDoorVars) == 0x30) ? 1 : -1];

#endif /* PVARS_SLIDING_DOOR_H */
