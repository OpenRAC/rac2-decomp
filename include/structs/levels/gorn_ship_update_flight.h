#ifndef STRUCTS_LEVELS_GORN_SHIP_UPDATE_FLIGHT_H
#define STRUCTS_LEVELS_GORN_SHIP_UPDATE_FLIGHT_H

#include "common.h"
#include "structs/moby.h"

typedef struct GornOwner {
    char pad00[0x11C];
    int flag11C;
    Moby *target;
    char pad124[0xC];
    int timer;
} GornOwner;

#endif
