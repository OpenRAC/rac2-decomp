#ifndef PVARS_JOBA_PURCHASE_H
#define PVARS_JOBA_PURCHASE_H

#include "common.h"

/*
 * Class 3733 (MOBY_CLASS_SHADY_SALESMAN).
 * Its update: UpdateJobaPurchaseController.
 */
typedef struct JobaPurchaseVars {
    /* 0x000 */ u8 pad_000[0x64];
    /* 0x064 */ f32 pitch;
    /* 0x068 */ f32 head_yaw;
    /* 0x06C */ u8 pad_06C[0x4];
    /* 0x070 */ f32 talk_distance;
    /* 0x074 */ u8 pad_074[0x74];
    /* 0x0E8 */ f32 neck_yaw;
    /* 0x0EC */ u8 pad_0EC[0x14];
    /* 0x100 */ f32 look_target[4];
    /* 0x110 */ u8 pad_110[0x4];
    /* 0x114 */ s32 timer_114;
    /* 0x118 */ s32 timer_118;
    /* 0x11C */ u8 pad_11C[0x2];
    /* 0x11E */ s16 timer_11E;
    /* 0x120 */ s32 cuboid_index;
    /* 0x124 */ s32 linked_moby;
    /* 0x128 */ u8 pad_128[0x8];
} JobaPurchaseVars;

typedef char JobaPurchaseVarsSizeCheck[(sizeof(JobaPurchaseVars) == 0x130) ? 1 : -1];

#endif /* PVARS_JOBA_PURCHASE_H */
