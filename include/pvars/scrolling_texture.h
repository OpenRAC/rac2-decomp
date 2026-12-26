#ifndef PVARS_SCROLLING_TEXTURE_H
#define PVARS_SCROLLING_TEXTURE_H

#include "common.h"

/*
 * Class 3071.
 * Its update: scrolling_l14_texture_update.
 */
typedef struct ScrollingTextureVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 pad_14[0xC];
} ScrollingTextureVars;

typedef char ScrollingTextureVarsSizeCheck[(sizeof(ScrollingTextureVars) == 0x20) ? 1 : -1];

#endif /* PVARS_SCROLLING_TEXTURE_H */
