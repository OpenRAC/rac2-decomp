#ifndef PVARS_SWAMP_BEAST_H
#define PVARS_SWAMP_BEAST_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct SwampBeastVars {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x5C];
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ u8 pad_98[0x4];
    /* 0x9C */ f32 unk_9C;
    /* 0xA0 */ u8 pad_A0[0x8];
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ u8 pad_AC[0x64];
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ f32 unk_114;
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ f32 unk_11C;
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ u8 pad_124[0xC];
    /* 0x130 */ f32 speed_a;
    /* 0x134 */ u8 pad_134[0x4];
    /* 0x138 */ f32 speed_b;
    /* 0x13C */ f32 unk_13C;
    /* 0x140 */ f32 unk_140;
    /* 0x144 */ u8 pad_144[0x8];
    /* 0x14C */ s32 unk_14C;
    /* 0x150 */ u8 pad_150[0x68];
    /* 0x1B8 */ f32 unk_1B8;
    /* 0x1BC */ u8 pad_1BC[0x44];
    /* 0x200 */ f32 unk_200[4];
    /* 0x210 */ f32 unk_210;
    /* 0x214 */ f32 movement_step;
    /* 0x218 */ f32 angular_step;
    /* 0x21C */ f32 unk_21C;
    /* 0x220 */ f32 unk_220;
    /* 0x224 */ u8 pad_224[0xC];
    /* 0x230 */ f32 unk_230[4];
    /* 0x240 */ void *target;
    /* 0x244 */ u32 unk_244;
    /* 0x248 */ u8 pad_248[0x70];
    /* 0x2B8 */ f32 unk_2B8;
    /* 0x2BC */ u8 pad_2BC[0x14];
    /* 0x2D0 */ f32 unk_2D0[4];
    /* 0x2E0 */ u8 pad_2E0[0x28];
    /* 0x308 */ s32 unk_308;
    /* 0x30C */ s32 unk_30C;
    /* 0x310 */ u8 pad_310[0x1C];
    /* 0x32C */ s32 handle;
    /* 0x330 */ s32 timer;
    /* 0x334 */ u8 pad_334[0x8];
    /* 0x33C */ void *unk_33C;
    /* 0x340 */ s32 unk_340;
    /* 0x344 */ u8 pad_344[0x8];
    /* 0x34C */ f32 height;
    /* 0x350 */ u32 unk_350;
    /* 0x354 */ u8 pad_354[0x10];
    /* 0x364 */ s32 unk_364;
    /* 0x368 */ void *unk_368;
    /* 0x36C */ void *unk_36C;
    /* 0x370 */ void *unk_370;
    /* 0x374 */ s32 unk_374;
    /* 0x378 */ s32 unk_378;
    /* 0x37C */ f32 unk_37C;
    /* 0x380 */ s32 unk_380;
    /* 0x384 */ u8 pad_384[0x4];
    /* 0x388 */ f32 range;
    /* 0x38C */ u8 pad_38C[0x4];
    /* 0x390 */ s32 unk_390;
    /* 0x394 */ s32 unk_394;
    /* 0x398 */ s32 unk_398;
    /* 0x39C */ f32 unk_39C;
} SwampBeastVars;

#endif /* PVARS_SWAMP_BEAST_H */
