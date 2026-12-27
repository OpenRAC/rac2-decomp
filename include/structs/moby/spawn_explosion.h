#ifndef STRUCTS_MOBY_SPAWN_EXPLOSION_H
#define STRUCTS_MOBY_SPAWN_EXPLOSION_H

#include "common.h"

typedef struct {
    short time, duration, visible, pad6;
    float inner, outer, fade, size;
    int orient, extra;
    int values[5];
    int mode, flags;
    char *owner;
} EffectState;

#endif
