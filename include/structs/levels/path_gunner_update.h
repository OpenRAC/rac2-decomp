#ifndef STRUCTS_LEVELS_PATH_GUNNER_UPDATE_H
#define STRUCTS_LEVELS_PATH_GUNNER_UPDATE_H

#include "common.h"

/* A path or object basis: three axes and the inverse computed from them. */
typedef struct {
    float direction[4];
    float side[4];
    float up[4];
    float inverse[16];
} Basis;

#endif
