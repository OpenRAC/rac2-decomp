#ifndef PVARS_LEVIATHAN_H
#define PVARS_LEVIATHAN_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct LeviathanVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x10];
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 pad_35[0x1BB];
    /* 0x1F0 */ f32 unk_1F0[4];
    /* 0x200 */ void *idle_target;
    /* 0x204 */ s32 unk_204;
    /* 0x208 */ u8 pad_208[0x10];
    /* 0x218 */ s32 unk_218;
    /* 0x21C */ u8 pad_21C[0x4];
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ u8 pad_224[0x4];
    /* 0x228 */ f32 primary_radius;
    /* 0x22C */ f32 unk_22C;
    /* 0x230 */ f32 unk_230;
    /* 0x234 */ f32 unk_234;
    /* 0x238 */ f32 unk_238;
    /* 0x23C */ u8 pad_23C[0x84];
    /* 0x2C0 */ f32 unk_2C0[4];
    /* 0x2D0 */ f32 unk_2D0;
    /* 0x2D4 */ u8 pad_2D4[0x4];
    /* 0x2D8 */ f32 unk_2D8;
    /* 0x2DC */ u8 pad_2DC[0x4];
    /* 0x2E0 */ f32 unk_2E0[4];
    /* 0x2F0 */ void *child;
    /* 0x2F4 */ u8 pad_2F4[0x4];
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ s32 unk_2FC;
    /* 0x300 */ u8 pad_300[0x4];
    /* 0x304 */ s32 unk_304;
    /* 0x308 */ s32 unk_308;
    /* 0x30C */ s32 unk_30C;
    /* 0x310 */ s32 unk_310;
    /* 0x314 */ void *unk_314;
} LeviathanVars;

#endif /* PVARS_LEVIATHAN_H */
