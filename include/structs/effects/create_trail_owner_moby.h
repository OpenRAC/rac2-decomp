#ifndef STRUCTS_EFFECTS_CREATE_TRAIL_OWNER_MOBY_H
#define STRUCTS_EFFECTS_CREATE_TRAIL_OWNER_MOBY_H

#include "common.h"

/* State block of the created object; only the fields used here. */
typedef struct {
    float f00;
    char pad04[0xC - 0x4];
    int f0C;
    int f10;
    int countdown;
    short entries[4];
    int words[4];
} OwnerState;

#endif
