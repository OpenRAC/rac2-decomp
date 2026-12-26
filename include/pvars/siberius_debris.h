#ifndef PVARS_SIBERIUS_DEBRIS_H
#define PVARS_SIBERIUS_DEBRIS_H

#include "common.h"

/*
 * Class 4776.
 * Its update: siberius_debris_update.
 */
typedef struct SiberiusDebrisVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 ratio;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 pad_28[0x8];
} SiberiusDebrisVars;

typedef char SiberiusDebrisVarsSizeCheck[(sizeof(SiberiusDebrisVars) == 0x30) ? 1 : -1];

#endif /* PVARS_SIBERIUS_DEBRIS_H */
