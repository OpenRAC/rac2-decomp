#ifndef PVARS_GRAVITY_BOMB_H
#define PVARS_GRAVITY_BOMB_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct GravityBombVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 normal[4];
    /* 0x20 */ f32 timer;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 pad_28[0x4];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
} GravityBombVars;

#endif /* PVARS_GRAVITY_BOMB_H */
