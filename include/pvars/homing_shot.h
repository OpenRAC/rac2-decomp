#ifndef PVARS_HOMING_SHOT_H
#define PVARS_HOMING_SHOT_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct HomingShotVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 timer_10;
    /* 0x14 */ s32 shot_age;
    /* 0x18 */ void *unk_18;
    /* 0x1C */ void *target;
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ u8 pad_30[0x4];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 timer_38;
    /* 0x3C */ u8 pad_3C[0x8];
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
} HomingShotVars;

#endif /* PVARS_HOMING_SHOT_H */
