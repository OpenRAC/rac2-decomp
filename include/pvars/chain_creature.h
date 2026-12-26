#ifndef PVARS_CHAIN_CREATURE_H
#define PVARS_CHAIN_CREATURE_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct ChainCreatureVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x8];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x8];
    /* 0x37 */ u8 unk_37;
    /* 0x38 */ u8 pad_38[0x10];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 pad_49[0x1];
    /* 0x4A */ u8 unk_4A;
    /* 0x4B */ u8 pad_4B[0x5];
    /* 0x50 */ f32 unk_50[4];
    /* 0x60 */ u8 pad_60[0xA0];
    /* 0x100 */ f32 unk_100[4];
    /* 0x110 */ u8 pad_110[0x214];
    /* 0x324 */ s32 unk_324;
    /* 0x328 */ s32 unk_328;
    /* 0x32C */ f32 unk_32C;
    /* 0x330 */ u8 pad_330[0x2C];
    /* 0x35C */ f32 unk_35C;
    /* 0x360 */ f32 unk_360;
    /* 0x364 */ s32 unk_364;
    /* 0x368 */ u8 pad_368[0x4];
    /* 0x36C */ s32 unk_36C;
    /* 0x370 */ s16 unk_370;
    /* 0x372 */ u8 pad_372[0x2];
    /* 0x374 */ s16 unk_374;
    /* 0x376 */ s16 unk_376;
    /* 0x378 */ s16 unk_378;
    /* 0x37A */ u8 pad_37A[0x12];
    /* 0x38C */ s32 sound;
} ChainCreatureVars;

#endif /* PVARS_CHAIN_CREATURE_H */
