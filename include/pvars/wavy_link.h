#ifndef PVARS_WAVY_LINK_H
#define PVARS_WAVY_LINK_H

#include "common.h"

struct Moby;

/*
 * A strip that waves between two objects.
 * Its function: gfx_draw_wavy_link_strip.
 */
typedef struct WavyLinkVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ u8 *target;
    /* 0x18 */ f32 angle;
    /* 0x1C */ f32 length;
    /* 0x20 */ f32 thickness;
} WavyLinkVars;

#endif /* PVARS_WAVY_LINK_H */
