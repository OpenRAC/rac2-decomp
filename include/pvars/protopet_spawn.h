#ifndef PVARS_PROTOPET_SPAWN_H
#define PVARS_PROTOPET_SPAWN_H

#include "common.h"
#include "structs/moby_blocks.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct ProtopetSpawnVars {
    /* 0x000 */ u8 pad_000[0x20];
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0xB0];
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ f32 unk_108;
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ u8 pad_110[0x70];
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ u8 pad_184[0x8C];
    /* 0x210 */ f32 start_position[4];
    /* 0x220 */ f32 start_rotation[4];
} ProtopetSpawnVars;

#endif /* PVARS_PROTOPET_SPAWN_H */
