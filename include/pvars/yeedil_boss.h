#ifndef PVARS_YEEDIL_BOSS_H
#define PVARS_YEEDIL_BOSS_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct YeedilBossVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 health;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x8];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x1];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 unk_35;
    /* 0x36 */ u8 ray_mask;
    /* 0x37 */ u8 pad_37[0x1];
    /* 0x38 */ void *unk_38;
    /* 0x3C */ u8 pad_3C[0xC];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 pad_49[0x1];
    /* 0x4A */ u8 unk_4A;
    /* 0x4B */ u8 pad_4B[0x5];
    /* 0x50 */ f32 radius;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ u8 pad_64[0x14];
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ u8 pad_80[0x54];
    /* 0xD4 */ void *unk_D4;
    /* 0xD8 */ u8 pad_D8[0x8];
    /* 0xE0 */ f32 unk_E0;
    /* 0xE4 */ u8 pad_E4[0x10];
    /* 0xF4 */ s32 unk_F4;
    /* 0xF8 */ f32 unk_F8;
    /* 0xFC */ u8 pad_FC[0x4];
    /* 0x100 */ f32 rate;
    /* 0x104 */ u8 pad_104[0x10C];
    /* 0x210 */ void *unk_210;
    /* 0x214 */ u8 pad_214[0x4];
    /* 0x218 */ s32 unk_218;
    /* 0x21C */ u8 pad_21C[0x4];
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ u8 pad_224[0xC];
    /* 0x230 */ u32 unk_230;
    /* 0x234 */ s32 unk_234;
    /* 0x238 */ s32 unk_238;
    /* 0x23C */ s32 group_23C;
    /* 0x240 */ s32 group_index;
    /* 0x244 */ s32 group_244;
    /* 0x248 */ u8 pad_248[0x50];
    /* 0x298 */ f32 unk_298;
    /* 0x29C */ u8 pad_29C[0x1544];
    /* 0x17E0 */ f32 unk_17E0[4];
    /* 0x17F0 */ u8 pad_17F0[0x10];
    /* 0x1800 */ f32 unk_1800;
    /* 0x1804 */ f32 unk_1804;
    /* 0x1808 */ u8 pad_1808[0x20];
    /* 0x1828 */ f32 unk_1828;
    /* 0x182C */ s32 unk_182C;
    /* 0x1830 */ u8 pad_1830[0x4];
    /* 0x1834 */ s32 unk_1834;
    /* 0x1838 */ f32 unk_1838;
    /* 0x183C */ s32 unk_183C;
    /* 0x1840 */ u8 pad_1840[0x8];
    /* 0x1848 */ s32 timer;
    /* 0x184C */ s32 unk_184C;
    /* 0x1850 */ u8 pad_1850[0x4];
    /* 0x1854 */ s32 unk_1854;
} YeedilBossVars;

#endif /* PVARS_YEEDIL_BOSS_H */
