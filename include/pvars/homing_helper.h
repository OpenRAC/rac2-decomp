#ifndef PVARS_HOMING_HELPER_H
#define PVARS_HOMING_HELPER_H

#include "common.h"

/*
 * Class 3969.
 * Its update: homing_helper_update.
 */
typedef struct HomingHelperVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ u8 pad_30[0x20];
    /* 0x50 */ void *unk_50;
    /* 0x54 */ s32 mode;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ f32 unk_5C;
} HomingHelperVars;

#endif /* PVARS_HOMING_HELPER_H */
