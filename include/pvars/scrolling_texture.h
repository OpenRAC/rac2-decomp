#ifndef PVARS_SCROLLING_TEXTURE_H
#define PVARS_SCROLLING_TEXTURE_H

#include "common.h"

/*
 * Class 3071.
 * Its update: scrolling_texture_update_l14.
 */
typedef struct ScrollingTextureVars {
    /* 0x00 */ f32 offset_u;
    /* 0x04 */ f32 step_u;
    /* 0x08 */ f32 offset_v;
    /* 0x0C */ f32 step_v;
    /* 0x10 */ s32 has_started;
    /* 0x14 */ u8 pad_14[0xC];
} ScrollingTextureVars;

typedef char ScrollingTextureVarsSizeCheck[(sizeof(ScrollingTextureVars) == 0x20) ? 1 : -1];

#endif /* PVARS_SCROLLING_TEXTURE_H */
