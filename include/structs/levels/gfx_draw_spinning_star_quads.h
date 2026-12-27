#ifndef STRUCTS_LEVELS_GFX_DRAW_SPINNING_STAR_QUADS_H
#define STRUCTS_LEVELS_GFX_DRAW_SPINNING_STAR_QUADS_H

#include "common.h"

/* the spin state at object + 0x68 */
typedef struct {
    float turn;
    s32 alpha;
    float spin;
} Spin;

typedef struct {
    s16 a;
    s16 b;
} Corner;

#endif
