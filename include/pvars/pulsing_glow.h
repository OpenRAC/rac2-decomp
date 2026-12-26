#ifndef PVARS_PULSING_GLOW_H
#define PVARS_PULSING_GLOW_H

#include "common.h"

/*
 * Class 3325.
 * Its update: pulsing_glow_update.
 */
typedef struct PulsingGlowVars {
    /* 0x00 */ f32 sum;
    /* 0x04 */ f32 phase_step;
    /* 0x08 */ u8 pad_08[0x8];
} PulsingGlowVars;

typedef char PulsingGlowVarsSizeCheck[(sizeof(PulsingGlowVars) == 0x10) ? 1 : -1];

#endif /* PVARS_PULSING_GLOW_H */
