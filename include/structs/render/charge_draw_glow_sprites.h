#ifndef STRUCTS_RENDER_CHARGE_DRAW_GLOW_SPRITES_H
#define STRUCTS_RENDER_CHARGE_DRAW_GLOW_SPRITES_H

#include "common.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ChargeVars {
    /* 0x00 */ u8 pad_00[0x1A];
    /* 0x1A */ s16 alpha;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20;
} ChargeVars;

#endif
