#ifndef PVARS_MINITURRET_GLOVE_H
#define PVARS_MINITURRET_GLOVE_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct MiniturretGloveVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 normal[4];
    /* 0x20 */ s32 timer;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 pad_28[0x8];
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ u8 pad_40[0x4];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s16 unk_4C;
    /* 0x4E */ u8 pad_4E[0x2];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ u8 pad_54[0x10];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 counter;
    /* 0x70 */ void *attached;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 unk_7C;
} MiniturretGloveVars;

#endif /* PVARS_MINITURRET_GLOVE_H */
