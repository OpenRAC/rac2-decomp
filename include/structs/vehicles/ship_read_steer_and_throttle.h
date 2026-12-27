#ifndef STRUCTS_VEHICLES_SHIP_READ_STEER_AND_THROTTLE_H
#define STRUCTS_VEHICLES_SHIP_READ_STEER_AND_THROTTLE_H

#include "common.h"

/* The vehicle's input block, at +0x1C0 of its motion record. */
typedef struct {
    char pad0[0x10];
    int flags;
    float steer_out;
    char pad18[4];
    float steer;
    char pad20[4];
    float throttle;
} Input;

#endif
