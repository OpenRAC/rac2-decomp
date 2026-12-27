#ifndef PVARS_GLOW_H
#define PVARS_GLOW_H

#include "common.h"

/*
 * Class 358.
 * Its update: glow_fade_update.
 */
typedef struct GlowVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 beam_points[4][4];
    /* 0x50 */ u32 unk_50;
    /* 0x54 */ u8 pad_54[0x10];
    /* 0x64 */ f32 beam_u_offset;
} GlowVars;

#endif /* PVARS_GLOW_H */
