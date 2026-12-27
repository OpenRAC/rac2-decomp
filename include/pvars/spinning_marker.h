#ifndef PVARS_SPINNING_MARKER_H
#define PVARS_SPINNING_MARKER_H

#include "common.h"

/*
 * Class 4398.
 * Its update: spinning_marker_update_l16, spinning_marker_update_l13.
 */
typedef struct SpinningMarkerVars {
    /* 0x00 */ f32 has_started;
    /* 0x04 */ f32 fade_a;
    /* 0x08 */ f32 fade_b;
    /* 0x0C */ f32 height;
    /* 0x10 */ u8 pad_10[0x10];
    /* 0x20 */ f32 angle;
    /* 0x24 */ u8 pad_24[0xC];
} SpinningMarkerVars;

typedef char SpinningMarkerVarsSizeCheck[(sizeof(SpinningMarkerVars) == 0x30) ? 1 : -1];

#endif /* PVARS_SPINNING_MARKER_H */
