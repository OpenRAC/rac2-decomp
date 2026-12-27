#ifndef STRUCTS_VEHICLES_RACER_DRAW_TRAIL_H
#define STRUCTS_VEHICLES_RACER_DRAW_TRAIL_H

#include "common.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RacerDraw2Vars {
    /* 0x00 */ u8 pad_00[0x32];
    /* 0x32 */ s16 point_count;
    /* 0x34 */ u8 pad_34[0x4];
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
} RacerDraw2Vars;

#endif
