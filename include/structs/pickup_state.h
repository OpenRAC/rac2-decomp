#ifndef STRUCTS_PICKUP_STATE_H
#define STRUCTS_PICKUP_STATE_H

#include "common.h"

/* A pickup: its item, how many there can be, and how fast it fades. */

typedef struct {
    char pad_00[0x60];
    int limit;
    char pad_64[4];
    int item;
    char pad_6C[8];
    float fade_rate;
    char pad_78[0x14];
} PickupState;

#endif
