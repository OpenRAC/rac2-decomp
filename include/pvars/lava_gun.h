#ifndef PVARS_LAVA_GUN_H
#define PVARS_LAVA_GUN_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct LavaGunVars {
    /* 0x00 */ f32 position[4];
    /* 0x10 */ f32 nozzle[4];
    /* 0x20 */ u8 pad_20[0x14];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 handle;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 ring_count;
    /* 0x48 */ s32 ring_head;
    /* 0x4C */ u8 pad_4C[0x4];
    /* 0x50 */ f32 stream_speed;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ f32 scroll_u;
    /* 0x5C */ f32 scroll_v;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
} LavaGunVars;

#endif /* PVARS_LAVA_GUN_H */
