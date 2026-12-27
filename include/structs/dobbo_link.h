#ifndef STRUCTS_DOBBO_LINK_H
#define STRUCTS_DOBBO_LINK_H

#include "common.h"
#include "structs/moby.h"

/* The beam that ties two objects on Dobbo together. */

/* State block of a beam link (class 0xD09), at its +0x68. */
typedef struct {
    float direction[4];
    float velocity[4];
    Moby *owner;
    Moby *partner;
    float radius;
    float f2c;
    int timer;
    float max_distance;
    float duration_f;
    int hit_timer;
} DobboLinkState;

#endif
