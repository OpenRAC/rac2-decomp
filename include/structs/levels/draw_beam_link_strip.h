#ifndef STRUCTS_LEVELS_DRAW_BEAM_LINK_STRIP_H
#define STRUCTS_LEVELS_DRAW_BEAM_LINK_STRIP_H

#include "common.h"

typedef struct SparkOutput {
    char pad00[16];
    float inverse;
    int pad14;
    unsigned color;
} SparkOutput;

#endif
