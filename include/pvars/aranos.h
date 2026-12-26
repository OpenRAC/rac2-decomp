#ifndef PVARS_ARANOS_H
#define PVARS_ARANOS_H

#include "common.h"

/*
 * Class 3859.
 * Its update: aranos_controller_update.
 */
typedef struct AranosVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 pad_14[0xC];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ u8 pad_3C[0x4];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 pad_48[0x8];
} AranosVars;

typedef char AranosVarsSizeCheck[(sizeof(AranosVars) == 0x50) ? 1 : -1];

#endif /* PVARS_ARANOS_H */
