#ifndef PVARS_LANCER_H
#define PVARS_LANCER_H

#include "common.h"

/*
 * Class 1490 (MOBY_CLASS_LANCER).
 * Its update: lancer_update.
 */
typedef struct LancerVars {
    /* 0x00 */ void *locked;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 owner_index;
    /* 0x14 */ u8 pad_14[0x10];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ void *unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 pad_38[0x4];
    /* 0x3C */ s32 unk_3C;
} LancerVars;

#endif /* PVARS_LANCER_H */
