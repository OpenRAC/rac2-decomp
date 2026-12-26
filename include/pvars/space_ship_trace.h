#ifndef PVARS_SPACE_SHIP_TRACE_H
#define PVARS_SPACE_SHIP_TRACE_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct SpaceShipTraceVars {
    /* 0x00 */ u8 pad_00[0x110];
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ f32 unk_114;
    /* 0x118 */ u8 pad_118[0x260];
    /* 0x378 */ s16 unk_378;
    /* 0x37A */ u8 pad_37A[0x16];
    /* 0x390 */ f32 unk_390[4];
} SpaceShipTraceVars;

#endif /* PVARS_SPACE_SHIP_TRACE_H */
