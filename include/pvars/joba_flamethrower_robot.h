#ifndef PVARS_JOBA_FLAMETHROWER_ROBOT_H
#define PVARS_JOBA_FLAMETHROWER_ROBOT_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct JobaFlamethrowerRobotVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 health;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x8];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x21];
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ s16 unk_52;
    /* 0x54 */ u8 unk_54;
    /* 0x55 */ u8 unk_55;
    /* 0x56 */ u8 unk_56;
    /* 0x57 */ u8 pad_57[0x13];
    /* 0x6A */ u8 unk_6A;
    /* 0x6B */ u8 pad_6B[0x1D];
    /* 0x88 */ s16 unk_88;
    /* 0x8A */ u8 pad_8A[0x46];
    /* 0xD0 */ f32 unk_D0[4];
    /* 0xE0 */ u8 pad_E0[0x4C];
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ u8 pad_130[0x78];
    /* 0x1A8 */ f32 unk_1A8;
    /* 0x1AC */ u8 pad_1AC[0x44];
    /* 0x1F0 */ f32 thresholds[4];
    /* 0x200 */ s32 unk_200;
    /* 0x204 */ u8 pad_204[0x2C];
    /* 0x230 */ f32 unk_230[4];
    /* 0x240 */ u8 pad_240[0x60];
    /* 0x2A0 */ f32 unk_2A0[4];
    /* 0x2B0 */ f32 unk_2B0[4];
    /* 0x2C0 */ u8 pad_2C0[0x4];
    /* 0x2C4 */ void *unk_2C4;
    /* 0x2C8 */ f32 unk_2C8;
    /* 0x2CC */ u8 pad_2CC[0x6];
    /* 0x2D2 */ s16 unk_2D2;
    /* 0x2D4 */ s16 mode;
    /* 0x2D6 */ u16 timer;
    /* 0x2D8 */ s16 active;
} JobaFlamethrowerRobotVars;

#endif /* PVARS_JOBA_FLAMETHROWER_ROBOT_H */
