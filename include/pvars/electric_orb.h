#ifndef PVARS_ELECTRIC_ORB_H
#define PVARS_ELECTRIC_ORB_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct ElectricOrbVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ f32 angle;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
} ElectricOrbVars;

#endif /* PVARS_ELECTRIC_ORB_H */
