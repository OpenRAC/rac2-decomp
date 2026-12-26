#ifndef PVARS_MOTHERSHIP_H
#define PVARS_MOTHERSHIP_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct MothershipVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ u8 pad_58[0x2A8];
    /* 0x300 */ f32 damage;
    /* 0x304 */ f32 shot_damage;
    /* 0x308 */ u8 pad_308[0x2C];
    /* 0x334 */ s16 unk_334;
    /* 0x336 */ s16 unk_336;
    /* 0x338 */ u8 pad_338[0x2];
    /* 0x33A */ s16 unk_33A;
    /* 0x33C */ s16 unk_33C;
    /* 0x33E */ u8 pad_33E[0x42];
    /* 0x380 */ f32 unk_380;
    /* 0x384 */ u8 pad_384[0x12];
    /* 0x396 */ s16 unk_396;
    /* 0x398 */ u8 pad_398[0x48];
    /* 0x3E0 */ f32 unk_3E0[4];
    /* 0x3F0 */ u8 pad_3F0[0x81];
    /* 0x471 */ u8 unk_471;
    /* 0x472 */ u8 pad_472[0x1];
    /* 0x473 */ u8 unk_473;
    /* 0x474 */ u8 pad_474[0x8];
    /* 0x47C */ f32 unk_47C;
    /* 0x480 */ u8 pad_480[0xC];
    /* 0x48C */ f32 unk_48C;
    /* 0x490 */ f32 active_fade_490;
    /* 0x494 */ f32 active_fade_494;
    /* 0x498 */ f32 active_fade_498;
    /* 0x49C */ f32 unk_49C;
    /* 0x4A0 */ f32 unk_4A0[4];
    /* 0x4B0 */ u8 pad_4B0[0x1];
    /* 0x4B1 */ u8 unk_4B1;
    /* 0x4B2 */ u8 pad_4B2[0xC6];
    /* 0x578 */ f32 unk_578;
    /* 0x57C */ u8 pad_57C[0x14];
    /* 0x590 */ s32 unk_590;
    /* 0x594 */ s32 unk_594;
    /* 0x598 */ s32 timer_598;
    /* 0x59C */ s32 unk_59C;
    /* 0x5A0 */ u8 pad_5A0[0xC];
    /* 0x5AC */ s32 unk_5AC;
    /* 0x5B0 */ s32 unk_5B0;
    /* 0x5B4 */ u8 pad_5B4[0xC];
    /* 0x5C0 */ f32 unk_5C0;
    /* 0x5C4 */ s32 timer_5C4;
    /* 0x5C8 */ s32 unk_5C8;
    /* 0x5CC */ s32 unk_5CC;
    /* 0x5D0 */ u8 pad_5D0[0xC];
    /* 0x5DC */ s32 unk_5DC;
} MothershipVars;

#endif /* PVARS_MOTHERSHIP_H */
