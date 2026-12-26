#ifndef PVARS_SCROLLING_TEXTURE3334_H
#define PVARS_SCROLLING_TEXTURE3334_H

#include "common.h"

/*
 * Class 3334.
 * Its update: scrolling_l09_texture_update.
 */
typedef struct ScrollingTexture3334Vars {
    /* 0x00 */ s32 texture_index;
    /* 0x04 */ f32 speed_u;
    /* 0x08 */ f32 speed_v;
    /* 0x0C */ u8 pad_0C[0x4];
} ScrollingTexture3334Vars;

typedef char ScrollingTexture3334VarsSizeCheck[(sizeof(ScrollingTexture3334Vars) == 0x10) ? 1 : -1];

#endif /* PVARS_SCROLLING_TEXTURE3334_H */
