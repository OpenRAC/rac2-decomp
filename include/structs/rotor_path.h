#ifndef STRUCTS_ROTOR_PATH_H
#define STRUCTS_ROTOR_PATH_H

#include "common.h"

/* A path as the number of its points and the points. */

/* A path stores its point count in a 16-byte header, followed by vectors. */
typedef struct RotorPath {
    int count;
    char pad04[12];
    float points[0][4];
} RotorPath;

#endif
