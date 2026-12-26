#ifndef GLOBALS_HERO_STATE_BLOCK_H
#define GLOBALS_HERO_STATE_BLOCK_H
#include "common.h"
#include "structs/vector.h"

/* The record of g_camera_l07_state: hero struct fields. */
typedef struct HeroStateBlock {
    /* 0x000 */ u8 pad_000[0x148];
    /* 0x148 */ f32 unk_148;
    /* 0x14C */ u8 pad_14C[0xC];
    /* 0x158 */ f32 angle;
    /* 0x15C */ u8 pad_15C[0x10];
    /* 0x16C */ s32 f16_c;
    /* 0x170 */ u8 pad_170[0x10];
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ s32 unk_184;
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 pad_18C[0xE4];
    /* 0x270 */ s32 phase;
    /* 0x274 */ u8 pad_274[0x5C];
    /* 0x2D0 */ VecQuad position;
    /* 0x2E0 */ u8 pad_2E0[0x5C];
    /* 0x33C */ u8 *riding;
    /* 0x340 */ s32 riding_flag;
    /* 0x344 */ u8 pad_344[0x2C];
    /* 0x370 */ VecQuad direction;
    /* 0x380 */ u8 pad_380[0x80];
    /* 0x400 */ s32 unk_400;
} HeroStateBlock;

#endif
