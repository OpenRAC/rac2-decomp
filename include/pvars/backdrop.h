#ifndef PVARS_BACKDROP_H
#define PVARS_BACKDROP_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct BackdropVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 scroll_v;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ s32 timer;
    /* 0x10 */ f32 scroll_u;
    /* 0x14 */ f32 low_scroll_v;
    /* 0x18 */ f32 low_scroll_u;
} BackdropVars;

#endif /* PVARS_BACKDROP_H */
