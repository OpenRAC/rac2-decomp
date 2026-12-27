#ifndef PVARS_SHOT_MOBY_H
#define PVARS_SHOT_MOBY_H

#include "common.h"

/*
 * Its update: shot_moby_update.
 */
typedef struct ShotMobyVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 timer;
    /* 0x14 */ u8 pad_14[0x8];
    /* 0x1C */ s32 unk_1_c;
    /* 0x20 */ s32 sound;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 pad_28[0x10];
    /* 0x38 */ void *target;
    /* 0x3C */ s32 unk_3_c;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
} ShotMobyVars;

#endif /* PVARS_SHOT_MOBY_H */
