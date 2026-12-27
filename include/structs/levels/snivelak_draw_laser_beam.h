#ifndef STRUCTS_LEVELS_SNIVELAK_DRAW_LASER_BEAM_H
#define STRUCTS_LEVELS_SNIVELAK_DRAW_LASER_BEAM_H

#include "common.h"

typedef struct {
    float position[4][4];
    u32 color[4];
    float uv[4][2];
    unsigned long packet[4];
} BeamBatch __attribute__((aligned(16)));

#endif
