#ifndef STRUCTS_LEVELS_UPDATE_SPLINE_PATH_CAMERA_H
#define STRUCTS_LEVELS_UPDATE_SPLINE_PATH_CAMERA_H

#include "common.h"

typedef struct {
    int segment;
    float distance;
    float length;
    float scale;
    float travelled;
    short started;
    short stop;
} PathMotion;

#endif
