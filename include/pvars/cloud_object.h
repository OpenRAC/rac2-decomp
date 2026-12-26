#ifndef PVARS_CLOUD_OBJECT_H
#define PVARS_CLOUD_OBJECT_H

#include "common.h"

/*
 * Classes 4885, 4903, 4904.
 * Its update: cloud_object_update.
 */
typedef struct CloudObjectVars {
    /* 0x00 */ f32 direction[4];
    /* 0x10 */ u8 pad_10[0x4];
    /* 0x14 */ s32 drop_chance;
    /* 0x18 */ f32 speed;
    /* 0x1C */ s32 timer;
    /* 0x20 */ u8 pad_20[0x8];
    /* 0x28 */ s32 path_point;
} CloudObjectVars;

#endif /* PVARS_CLOUD_OBJECT_H */
