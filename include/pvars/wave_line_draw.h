#ifndef PVARS_WAVE_LINE_DRAW_H
#define PVARS_WAVE_LINE_DRAW_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct WaveLineDrawVars {
    /* 0x00 */ s32 points_00;
    /* 0x04 */ s32 points_04;
    /* 0x08 */ u8 pad_08[0xC];
    /* 0x14 */ f32 scroll;
    /* 0x18 */ u8 pad_18[0xC];
    /* 0x24 */ u32 line_color;
    /* 0x28 */ u8 pad_28[0x8];
    /* 0x30 */ f32 end_position[4];
} WaveLineDrawVars;

#endif /* PVARS_WAVE_LINE_DRAW_H */
