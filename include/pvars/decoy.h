#ifndef PVARS_DECOY_H
#define PVARS_DECOY_H

#include "common.h"

/*
 * Class 203 (MOBY_CLASS_DECOY).
 * Its update: decoy_update.
 */
typedef struct DecoyVars {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 pad_0A[0x2];
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ f32 destination[4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ s32 timer_28;
    /* 0x2C */ s32 timer_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ void *unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ f32 side_distance;
    /* 0x4C */ f32 speed;
} DecoyVars;

#endif /* PVARS_DECOY_H */
