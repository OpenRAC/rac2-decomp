#ifndef PVARS_PLASMA_COIL_BEAM_H
#define PVARS_PLASMA_COIL_BEAM_H

#include "common.h"

struct Moby;

/*
 * The shot of the Plasma Coil: beams to what it hits.
 * Its function: plasma_coil_draw_beams.
 */
typedef struct PlasmaCoilBeamVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 strength;
} PlasmaCoilBeamVars;

#endif /* PVARS_PLASMA_COIL_BEAM_H */
