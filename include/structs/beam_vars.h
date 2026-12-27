#ifndef STRUCTS_BEAM_VARS_H
#define STRUCTS_BEAM_VARS_H

#include "common.h"

/* A beam with glowing ends: its direction, spin and brightness. */

/* the beam's own variables (the object's +0x68 block) */
typedef struct {
    float dir[4] __attribute__((aligned(16)));
    float pad10[3];
    float spin;
    float pad20[2];
    float scroll;
    s32 fade;
    float glow;
    float len;
    float back;
    float width;
} BeamVars;

#endif
