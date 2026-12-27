#ifndef PVARS_JOBA_FLAMETHROWER_ROBOT_H
#define PVARS_JOBA_FLAMETHROWER_ROBOT_H

#include "common.h"
#include "structs/moby_blocks.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct JobaFlamethrowerRobotVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ HitReaction reaction;
    /* 0x100 */ u8 pad_100[0x2C];
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ u8 pad_130[0x78];
    /* 0x1A8 */ f32 unk_1A8;
    /* 0x1AC */ u8 pad_1AC[0x44];
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ u8 pad_210[0x20];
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
