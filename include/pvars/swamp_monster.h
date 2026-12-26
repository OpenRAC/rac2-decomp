#ifndef PVARS_SWAMP_MONSTER_H
#define PVARS_SWAMP_MONSTER_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct SwampMonsterVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ u8 pad_28[0x10];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u16 unk_3C;
    /* 0x3E */ u8 pad_3E[0x22];
    /* 0x60 */ f32 unk_60[4];
    /* 0x70 */ f32 unk_70[4];
    /* 0x80 */ f32 unk_80[4];
    /* 0x90 */ u8 pad_90[0x8];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad_9C[0x4];
    /* 0xA0 */ s32 unk_A0;
    /* 0xA4 */ u8 pad_A4[0x4];
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ u8 pad_AC[0x4];
    /* 0xB0 */ s32 group;
    /* 0xB4 */ u8 pad_B4[0x8];
    /* 0xBC */ s32 unk_BC;
    /* 0xC0 */ u8 pad_C0[0xC];
    /* 0xCC */ s32 unk_CC;
    /* 0xD0 */ s32 request_key_D0;
    /* 0xD4 */ s32 request_key_D4;
    /* 0xD8 */ s32 request_D8;
    /* 0xDC */ s32 request_DC;
    /* 0xE0 */ u8 pad_E0[0x40];
    /* 0x120 */ void *unk_120;
    /* 0x124 */ s32 unk_124;
    /* 0x128 */ u8 pad_128[0x178];
    /* 0x2A0 */ f32 target[4];
    /* 0x2B0 */ u8 pad_2B0[0x1C];
    /* 0x2CC */ s32 unk_2CC;
    /* 0x2D0 */ u8 pad_2D0[0x18];
    /* 0x2E8 */ f32 unk_2E8;
    /* 0x2EC */ f32 unk_2EC;
} SwampMonsterVars;

#endif /* PVARS_SWAMP_MONSTER_H */
