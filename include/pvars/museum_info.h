#ifndef PVARS_MUSEUM_INFO_H
#define PVARS_MUSEUM_INFO_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct MuseumInfoVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} MuseumInfoVars;

#endif /* PVARS_MUSEUM_INFO_H */
