#ifndef STRUCTS_LEVELS_GFX_DRAW_LASER_BEAM_H
#define STRUCTS_LEVELS_GFX_DRAW_LASER_BEAM_H

#include "common.h"

typedef struct {
    float direction[4];
    float pad10[3];
    float angle;
    float pad20[2];
    float scroll;
} BeamState;

#endif
