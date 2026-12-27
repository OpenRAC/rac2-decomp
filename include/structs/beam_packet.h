#ifndef STRUCTS_BEAM_PACKET_H
#define STRUCTS_BEAM_PACKET_H

#include "common.h"
#include "structs/vector.h"

/* A beam's four corners and colors, and its GS registers. */

typedef struct {
    Vec4 point[4];
    unsigned int color[4];
    float uv[8];
    unsigned long tag, tex, alpha, test;
} BeamPacket;

#endif
