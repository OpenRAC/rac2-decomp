#ifndef STRUCTS_PULSE_MARKER_H
#define STRUCTS_PULSE_MARKER_H

#include "common.h"

/* The part of a marker's settings with its pulse. */

/* Overlays for an owner (L06Obj) and the state block it points to (PulseMarkerConfig); only the fields the
   next two functions touch are named. */
typedef struct {
    char pad0[0x220];
    float vec[4];
    char pad1[0x324 - 0x230];
    float scale;
    float angle;
    float blend;
    int stamp;
} PulseMarkerConfig;

#endif
