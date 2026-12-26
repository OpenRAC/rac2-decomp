#ifndef PVARS_BOLT_PURCHASE_H
#define PVARS_BOLT_PURCHASE_H

#include "common.h"

/*
 * Class 4518.
 * Its update: UpdateBoltPurchaseMoby.
 */
typedef struct BoltPurchaseVars {
    /* 0x000 */ u8 pad_000[0x64];
    /* 0x064 */ f32 pitch;
    /* 0x068 */ f32 head_yaw;
    /* 0x06C */ u8 pad_06C[0x4];
    /* 0x070 */ f32 talk_distance;
    /* 0x074 */ u8 pad_074[0x74];
    /* 0x0E8 */ f32 neck_yaw;
    /* 0x0EC */ u8 pad_0EC[0x14];
    /* 0x100 */ f32 unk_100[4];
    /* 0x110 */ u8 pad_110[0x4];
    /* 0x114 */ s32 look_frames;
    /* 0x118 */ s32 look_delay;
    /* 0x11C */ u8 pad_11C[0x2];
    /* 0x11E */ u16 idle_delay;
    /* 0x120 */ s32 cuboid_index;
    /* 0x124 */ s32 linked_moby;
    /* 0x128 */ u8 pad_128[0x8];
} BoltPurchaseVars;

typedef char BoltPurchaseVarsSizeCheck[(sizeof(BoltPurchaseVars) == 0x130) ? 1 : -1];

#endif /* PVARS_BOLT_PURCHASE_H */
