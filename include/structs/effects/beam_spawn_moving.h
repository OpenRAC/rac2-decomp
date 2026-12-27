#ifndef STRUCTS_EFFECTS_BEAM_SPAWN_MOVING_H
#define STRUCTS_EFFECTS_BEAM_SPAWN_MOVING_H

#include "common.h"
#include "structs/vector.h"

typedef struct {
    char pad00[0x10];
    short frames, mode;
    float rate;
    short slot, handle;
    char *target;
    VecQuad velocity, origin;
} BeamState;

#endif
