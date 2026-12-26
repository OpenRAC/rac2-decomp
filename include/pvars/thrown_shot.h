#ifndef PVARS_THROWN_SHOT_H
#define PVARS_THROWN_SHOT_H

#include "common.h"

/*
 * Class 2715.
 * Its update: thrown_shot_update.
 */
typedef struct ThrownShotVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 timer;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 pad_18[0x4];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 sound;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 pad_28[0x10];
    /* 0x38 */ void *hit_object;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
} ThrownShotVars;

#endif /* PVARS_THROWN_SHOT_H */
