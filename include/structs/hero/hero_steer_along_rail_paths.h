#ifndef STRUCTS_HERO_HERO_STEER_ALONG_RAIL_PATHS_H
#define STRUCTS_HERO_HERO_STEER_ALONG_RAIL_PATHS_H

#include "common.h"

typedef struct {
    int paths[20];
    float velocity[4];
    float speed, radius;
    int initialized, pad6C, count;
} RailState;

/* Precomputes path segment lengths and steers the hero along the nearest active path. */
typedef struct {
    float f[4];
} HeroSteerAlongVars;

#endif
