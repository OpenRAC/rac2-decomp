#ifndef PVARS_WARP_RING_H
#define PVARS_WARP_RING_H

#include "common.h"

/*
 * Class 3921.
 * Its update: warp_ring_update.
 */
typedef struct WarpRingVars {
    /* 0x00 */ s32 primary;
    /* 0x04 */ s32 secondary;
    /* 0x08 */ s32 flag_a;
    /* 0x0C */ s32 flag_b; /* 0x00 */
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 pad_14[0xC];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24; /* 0x20 */
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 i2_c; /* 0x28 */
    /* 0x30 */ u8 pad_30[0x4];
    /* 0x34 */ f32 timer; /* 0x34 */
    /* 0x38 */ s32 enabled;
    /* 0x3C */ s32 busy;
    /* 0x40 */ s32 locked; /* 0x38 */
} WarpRingVars;

#endif /* PVARS_WARP_RING_H */
