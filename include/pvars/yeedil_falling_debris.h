#ifndef PVARS_YEEDIL_FALLING_DEBRIS_H
#define PVARS_YEEDIL_FALLING_DEBRIS_H

#include "common.h"

/*
 * Class 4525.
 * Its update: falling_l20_debris_update.
 */
typedef struct YeedilFallingDebrisVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
} YeedilFallingDebrisVars;

#endif /* PVARS_YEEDIL_FALLING_DEBRIS_H */
