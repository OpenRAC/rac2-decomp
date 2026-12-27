#ifndef STRUCTS_EFFECTS_FLARE_SPAWN_H
#define STRUCTS_EFFECTS_FLARE_SPAWN_H

#include "common.h"

typedef struct SpawnState {
    short life;
    short timer;
    short delay;
    short pad06;
    float outer, inner, fade, size;
    int flags, control, kind, red, green, blue, enabled, extra;
} SpawnState;

#endif
