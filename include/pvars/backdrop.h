#ifndef PVARS_BACKDROP_H
#define PVARS_BACKDROP_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct BackdropVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ s32 timer;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
} BackdropVars;

#endif /* PVARS_BACKDROP_H */
