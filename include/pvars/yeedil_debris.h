#ifndef PVARS_YEEDIL_DEBRIS_H
#define PVARS_YEEDIL_DEBRIS_H

#include "common.h"

/*
 * Class 4698.
 * Its update: debris_l20_update.
 */
typedef struct YeedilDebrisVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 velocity_z;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 timer;
} YeedilDebrisVars;

#endif /* PVARS_YEEDIL_DEBRIS_H */
