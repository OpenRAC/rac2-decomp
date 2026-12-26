#ifndef PVARS_SWEEPER_BOT_H
#define PVARS_SWEEPER_BOT_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct SweeperBotVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x2A];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 turn_acceleration_64;
    /* 0x68 */ f32 turn_acceleration_68;
    /* 0x6C */ f32 max_turn_speed;
    /* 0x70 */ f32 acceleration_70;
    /* 0x74 */ f32 acceleration_74;
    /* 0x78 */ f32 max_speed;
    /* 0x7C */ u8 pad_7C[0x4];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ u8 pad_88[0x4];
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ u8 pad_90[0xE0];
    /* 0x170 */ f32 unk_170;
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ u8 pad_178[0x4];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ u8 pad_180[0x8];
    /* 0x188 */ s32 mode;
    /* 0x18C */ u8 pad_18C[0x104];
    /* 0x290 */ s32 unk_290;
    /* 0x294 */ s32 unk_294;
    /* 0x298 */ u8 pad_298[0x4];
    /* 0x29C */ s32 unk_29C;
    /* 0x2A0 */ u64 unk_2A0;
    /* 0x2A8 */ u8 pad_2A8[0x4];
    /* 0x2AC */ s32 unk_2AC;
    /* 0x2B0 */ f32 unk_2B0[4];
    /* 0x2C0 */ u8 pad_2C0[0x28];
    /* 0x2E8 */ f32 phase;
} SweeperBotVars;

#endif /* PVARS_SWEEPER_BOT_H */
