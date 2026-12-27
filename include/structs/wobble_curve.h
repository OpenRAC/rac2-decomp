#ifndef STRUCTS_WOBBLE_CURVE_H
#define STRUCTS_WOBBLE_CURVE_H

#include "common.h"

/*
 * A beam or a bolt that never stands still: a curve from start to end. How the curve leaves each end
 * (bend) goes round, so its middle swings. curve_build_jittered_points_alt makes the points to draw.
 * The second index 0 is for start, 1 for end.
 */
typedef struct WobbleCurve {
    /* 0x00 */ f32 start[4];
    /* 0x10 */ f32 end[4];
    /* 0x20 */ f32 bend[2][4]; /* from the angles and the size below */
    /* 0x40 */ f32 bend_angle[2][4];
    /* 0x60 */ f32 bend_turn[2][4]; /* added to the angles each frame */
    /* 0x80 */ f32 bend_size[2][4];
} WobbleCurve;

typedef char WobbleCurveSizeCheck[(sizeof(WobbleCurve) == 0xA0) ? 1 : -1];

#endif /* STRUCTS_WOBBLE_CURVE_H */
