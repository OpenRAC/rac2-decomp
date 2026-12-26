#ifndef PVARS_COLOR_FADE_SYNC_H
#define PVARS_COLOR_FADE_SYNC_H

#include "common.h"

/*
 * Class 1060.
 * Its update: color_l12_fade_update.
 */
typedef struct ColorFadeSyncVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u32 packed_color;
    /* 0x08 */ void *unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
} ColorFadeSyncVars;

typedef char ColorFadeSyncVarsSizeCheck[(sizeof(ColorFadeSyncVars) == 0x10) ? 1 : -1];

#endif /* PVARS_COLOR_FADE_SYNC_H */
