#ifndef PVARS_JOBA_BOSS_H
#define PVARS_JOBA_BOSS_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct JobaBossVars {
    /* 0x00 */ u8 pad_00[0x140];
    /* 0x140 */ s32 unk_140;
    /* 0x144 */ u8 pad_144[0x3C];
    /* 0x180 */ void *unk_180;
    /* 0x184 */ u8 pad_184[0xC];
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ s32 counter;
    /* 0x19C */ u8 pad_19C[0x14];
    /* 0x1B0 */ s32 timer;
    /* 0x1B4 */ u8 pad_1B4[0xFC];
    /* 0x2B0 */ s16 unk_2B0;
    /* 0x2B2 */ s16 unk_2B2;
    /* 0x2B4 */ u8 pad_2B4[0xA];
    /* 0x2BE */ s16 unk_2BE;
    /* 0x2C0 */ s16 unk_2C0;
    /* 0x2C2 */ u8 pad_2C2[0xE];
    /* 0x2D0 */ s16 unk_2D0;
} JobaBossVars;

#endif /* PVARS_JOBA_BOSS_H */
