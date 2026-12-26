#ifndef PVARS_SNIVELAK_TURRET_H
#define PVARS_SNIVELAK_TURRET_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct SnivelakTurretVars {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u8 pad_68[0x8];
    /* 0x70 */ f32 unk_70[4];
    /* 0x80 */ u8 pad_80[0x10];
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ f32 unk_98;
    /* 0x9C */ u8 pad_9C[0x8];
    /* 0xA4 */ s32 unk_A4;
    /* 0xA8 */ u8 pad_A8[0x1F0];
    /* 0x298 */ f32 unk_298;
    /* 0x29C */ u8 pad_29C[0x1C];
    /* 0x2B8 */ f32 unk_2B8;
    /* 0x2BC */ u8 pad_2BC[0x78];
    /* 0x334 */ f32 unk_334;
} SnivelakTurretVars;

#endif /* PVARS_SNIVELAK_TURRET_H */
