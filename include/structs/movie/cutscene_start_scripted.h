#ifndef STRUCTS_MOVIE_CUTSCENE_START_SCRIPTED_H
#define STRUCTS_MOVIE_CUTSCENE_START_SCRIPTED_H

#include "common.h"

typedef struct {
    char pad0[4];
    short mode;
    char pad6[0x1e];
    int destination, count;
    char pad2c[0x40];
    short progress;
    char pad6e[4];
    short state;
} Transition;

#endif
