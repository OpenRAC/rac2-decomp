#ifndef PVARS_MUCKDWELLER_H
#define PVARS_MUCKDWELLER_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct MuckdwellerVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x168];
    /* 0x18C */ s32 unk_18C;
    /* 0x190 */ f32 unk_190[4];
    /* 0x1A0 */ u8 pad_1A0[0x34];
    /* 0x1D4 */ f32 target_angle;
    /* 0x1D8 */ f32 unk_1D8;
    /* 0x1DC */ f32 accel;
    /* 0x1E0 */ u8 pad_1E0[0x4];
    /* 0x1E4 */ f32 acceleration;
    /* 0x1E8 */ u8 pad_1E8[0x14];
    /* 0x1FC */ s32 unk_1FC;
    /* 0x200 */ u8 pad_200[0x10];
    /* 0x210 */ f32 unk_210[4];
    /* 0x220 */ u8 pad_220[0x28];
    /* 0x248 */ void *unk_248;
    /* 0x24C */ u8 pad_24C[0x64];
    /* 0x2B0 */ f32 target_2B0[4];
    /* 0x2C0 */ u8 pad_2C0[0x20];
    /* 0x2E0 */ f32 unk_2E0;
    /* 0x2E4 */ f32 unk_2E4;
    /* 0x2E8 */ u8 pad_2E8[0x8];
    /* 0x2F0 */ void *target_2F0;
    /* 0x2F4 */ s32 unk_2F4;
    /* 0x2F8 */ u8 pad_2F8[0x88];
    /* 0x380 */ f32 unk_380;
    /* 0x384 */ f32 unk_384;
    /* 0x388 */ s32 unk_388;
    /* 0x38C */ u8 pad_38C[0x4];
    /* 0x390 */ f32 target_390[4];
    /* 0x3A0 */ u8 pad_3A0[0x20];
    /* 0x3C0 */ s32 unk_3C0;
    /* 0x3C4 */ u8 pad_3C4[0x12];
    /* 0x3D6 */ s16 timer_3D6;
    /* 0x3D8 */ s16 timer_3D8;
    /* 0x3DA */ s16 unk_3DA;
    /* 0x3DC */ f32 unk_3DC;
    /* 0x3E0 */ u8 pad_3E0[0x10];
    /* 0x3F0 */ void *particle;
    /* 0x3F4 */ f32 distance;
    /* 0x3F8 */ s32 unk_3F8;
    /* 0x3FC */ void *unk_3FC;
    /* 0x400 */ void *unk_400;
    /* 0x404 */ s32 timer_404;
    /* 0x408 */ s32 unk_408;
    /* 0x40C */ u8 pad_40C[0x4];
    /* 0x410 */ s32 unk_410;
    /* 0x414 */ u8 pad_414[0x8];
    /* 0x41C */ s32 unk_41C;
} MuckdwellerVars;

#endif /* PVARS_MUCKDWELLER_H */
