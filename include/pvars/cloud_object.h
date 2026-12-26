#ifndef PVARS_CLOUD_OBJECT_H
#define PVARS_CLOUD_OBJECT_H

#include "common.h"

/*
 * Classes 4885, 4903, 4904.
 * Its update: cloud_object_update.
 */
typedef struct CloudObjectVars {
    /* 0x00 */ f32 unk_00[4];
    /* 0x10 */ u8 pad_10[0x4];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 pad_18[0x10];
    /* 0x28 */ s32 unk_28;
} CloudObjectVars;

#endif /* PVARS_CLOUD_OBJECT_H */
