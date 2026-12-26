#ifndef PVARS_LIGHTNING_STRIP_CALL_CTOR_H
#define PVARS_LIGHTNING_STRIP_CALL_CTOR_H

#include "common.h"

/*
 * Class 4926.
 * Its update: lightning_strip_refresh_call_ctor.
 */
typedef struct LightningStripCallCtorVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 duration;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 third;
    /* 0x20 */ f32 width;
    /* 0x24 */ f32 height;
    /* 0x28 */ f32 fade;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 texture;
    /* 0x34 */ f32 jitter;
} LightningStripCallCtorVars;

#endif /* PVARS_LIGHTNING_STRIP_CALL_CTOR_H */
