#ifndef PVARS_ENDAKO_BOSS_H
#define PVARS_ENDAKO_BOSS_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct EndakoBossVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 ratio;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x2A];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ u8 pad_60[0x20];
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ u8 pad_84[0x4];
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ u8 pad_8C[0x8];
    /* 0x94 */ s32 cuboid_index;
    /* 0x98 */ u8 pad_98[0xC];
    /* 0xA4 */ s32 unk_A4;
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ s32 unk_AC;
    /* 0xB0 */ s32 request_key_B0;
    /* 0xB4 */ s32 request_key_B4;
    /* 0xB8 */ s32 request;
    /* 0xBC */ u8 pad_BC[0x15];
    /* 0xD1 */ u8 unk_D1;
    /* 0xD2 */ u8 pad_D2[0x86];
    /* 0x158 */ f32 unk_158;
    /* 0x15C */ u8 pad_15C[0x1C];
    /* 0x178 */ f32 unk_178;
    /* 0x17C */ u8 pad_17C[0x5C];
    /* 0x1D8 */ f32 unk_1D8;
    /* 0x1DC */ u8 pad_1DC[0x1C];
    /* 0x1F8 */ f32 unk_1F8;
    /* 0x1FC */ u8 pad_1FC[0x7C];
    /* 0x278 */ f32 unk_278;
    /* 0x27C */ u8 pad_27C[0x14];
    /* 0x290 */ f32 unk_290[4];
    /* 0x2A0 */ f32 unk_2A0[4];
    /* 0x2B0 */ u8 pad_2B0[0x8];
    /* 0x2B8 */ f32 unk_2B8;
    /* 0x2BC */ u8 pad_2BC[0x4];
    /* 0x2C0 */ f32 unk_2C0;
    /* 0x2C4 */ void *unk_2C4;
    /* 0x2C8 */ s32 unk_2C8;
    /* 0x2CC */ void *path;
    /* 0x2D0 */ f32 blend;
    /* 0x2D4 */ s32 unk_2D4;
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ s32 unk_2DC;
    /* 0x2E0 */ s32 timer_2E0;
    /* 0x2E4 */ u32 timer_2E4;
    /* 0x2E8 */ f32 unk_2E8;
    /* 0x2EC */ f32 unk_2EC;
    /* 0x2F0 */ f32 unk_2F0;
    /* 0x2F4 */ f32 unk_2F4;
    /* 0x2F8 */ f32 unk_2F8;
    /* 0x2FC */ f32 unk_2FC;
    /* 0x300 */ f32 unk_300;
    /* 0x304 */ f32 unk_304;
    /* 0x308 */ u8 pad_308[0x18];
    /* 0x320 */ s32 unk_320;
    /* 0x324 */ u8 pad_324[0xC];
    /* 0x330 */ s32 side;
    /* 0x334 */ u8 pad_334[0x4];
    /* 0x338 */ f32 unk_338;
    /* 0x33C */ s32 timer_33C;
    /* 0x340 */ u8 pad_340[0x7C];
    /* 0x3BC */ s32 unk_3BC;
    /* 0x3C0 */ s16 unk_3C0;
    /* 0x3C2 */ s16 unk_3C2;
    /* 0x3C4 */ u8 pad_3C4[0x8];
    /* 0x3CC */ s32 sound;
    /* 0x3D0 */ u8 pad_3D0[0x38];
    /* 0x408 */ s32 unk_408;
    /* 0x40C */ s32 slot_index;
    /* 0x410 */ u16 unk_410;
} EndakoBossVars;

#endif /* PVARS_ENDAKO_BOSS_H */
