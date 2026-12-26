#ifndef PVARS_PROTOPET_SPAWN_H
#define PVARS_PROTOPET_SPAWN_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct ProtopetSpawnVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 frames_left;
    /* 0x24 */ s16 start_frames;
    /* 0x26 */ u8 pad_26[0xDA];
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ f32 unk_108;
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ u8 pad_110[0x70];
    /* 0x180 */ s32 unk_180;
} ProtopetSpawnVars;

#endif /* PVARS_PROTOPET_SPAWN_H */
