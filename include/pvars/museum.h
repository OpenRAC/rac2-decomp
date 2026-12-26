#ifndef PVARS_MUSEUM_H
#define PVARS_MUSEUM_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct MuseumVars {
    /* 0x00 */ u8 pad_00[0x2];
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 pad_06[0x2];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 pad_10[0x8];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 pad_20[0x120];
    /* 0x140 */ s32 unk_140;
    /* 0x144 */ s32 unk_144;
} MuseumVars;

#endif /* PVARS_MUSEUM_H */
