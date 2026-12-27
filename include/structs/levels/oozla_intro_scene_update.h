#ifndef STRUCTS_LEVELS_OOZLA_INTRO_SCENE_UPDATE_H
#define STRUCTS_LEVELS_OOZLA_INTRO_SCENE_UPDATE_H

#include "common.h"

/* The clear proves an 80-byte state span; this view covers that span. */
typedef struct TrailCamera {
    float target[4];
    float position[4];
    float unused20;
    float distance;
    unsigned char tail[0x28];
} TrailCamera;

#endif
