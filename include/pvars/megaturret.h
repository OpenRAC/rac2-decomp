#ifndef PVARS_MEGATURRET_H
#define PVARS_MEGATURRET_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct MegaturretVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ u8 pad_30[0x10];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 pad_48[0x8];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ u8 pad_54[0x8];
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ void *target;
    /* 0x68 */ s32 unk_68;
} MegaturretVars;

#endif /* PVARS_MEGATURRET_H */
