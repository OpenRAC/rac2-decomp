#ifndef PVARS_TODANO_GUARD_H
#define PVARS_TODANO_GUARD_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct TodanoGuardVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 pad_24[0x80];
    /* 0xA4 */ f32 unk_A4;
    /* 0xA8 */ u8 pad_A8[0x8];
    /* 0xB0 */ f32 unk_B0;
    /* 0xB4 */ u8 pad_B4[0xA];
    /* 0xBE */ s8 unk_BE;
    /* 0xBF */ s8 unk_BF;
    /* 0xC0 */ u8 pad_C0[0xC];
    /* 0xCC */ s32 unk_CC;
    /* 0xD0 */ f32 unk_D0[4];
    /* 0xE0 */ u8 pad_E0[0x34];
    /* 0x114 */ f32 accel;
    /* 0x118 */ f32 brake;
    /* 0x11C */ f32 max_speed;
    /* 0x120 */ u8 pad_120[0x18];
    /* 0x138 */ s32 unk_138;
    /* 0x13C */ u8 pad_13C[0xB4];
    /* 0x1F0 */ f32 unk_1F0[4];
    /* 0x200 */ void *unk_200;
    /* 0x204 */ s32 unk_204;
    /* 0x208 */ u8 pad_208[0x6C];
    /* 0x274 */ f32 unk_274;
    /* 0x278 */ f32 unk_278;
    /* 0x27C */ u8 pad_27C[0x38];
    /* 0x2B4 */ s32 path_index_2B4;
    /* 0x2B8 */ u8 pad_2B8[0x4];
    /* 0x2BC */ s32 path_index_2BC;
    /* 0x2C0 */ u8 pad_2C0[0x18];
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ s32 unk_2DC;
    /* 0x2E0 */ u8 pad_2E0[0x4];
    /* 0x2E4 */ u16 guard_attack_sequence;
    /* 0x2E6 */ u8 pad_2E6[0x6];
    /* 0x2EC */ f32 unk_2EC;
    /* 0x2F0 */ u8 pad_2F0[0x8];
    /* 0x2F8 */ void *target;
    /* 0x2FC */ u8 pad_2FC[0x11];
    /* 0x30D */ u8 unk_30D;
    /* 0x30E */ u8 pad_30E[0x7A];
    /* 0x388 */ f32 unk_388;
} TodanoGuardVars;

#endif /* PVARS_TODANO_GUARD_H */
