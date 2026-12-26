#ifndef PVARS_MAKTAR_NEBULA_ARENA_H
#define PVARS_MAKTAR_NEBULA_ARENA_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct MaktarNebulaArenaVars {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 pad_44[0x1C];
    /* 0x60 */ s32 alive_count;
    /* 0x64 */ f32 health_sum;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ u8 pad_70[0x20];
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ s32 unk_9C;
    /* 0xA0 */ s32 unk_A0;
    /* 0xA4 */ s32 unk_A4;
    /* 0xA8 */ u8 pad_A8[0x68];
    /* 0x110 */ s32 unk_110;
    /* 0x114 */ u8 pad_114[0x4];
    /* 0x118 */ s16 unk_118;
    /* 0x11A */ s16 timer;
    /* 0x11C */ s16 unwrapped_index;
    /* 0x11E */ u16 reload_time;
    /* 0x120 */ s16 unk_120;
    /* 0x122 */ s16 unk_122;
    /* 0x124 */ u8 pad_124[0x2];
    /* 0x126 */ s16 unk_126;
    /* 0x128 */ s16 unk_128;
} MaktarNebulaArenaVars;

#endif /* PVARS_MAKTAR_NEBULA_ARENA_H */
