#ifndef STRUCTS_REGION_SCAN_H
#define STRUCTS_REGION_SCAN_H

#include "common.h"

/* A region that looks for objects inside it. */

typedef struct {
    int region[4];
    int entered;
    int hint14;
    int hint18;
    int hint1c;
    char pad20[0xc];
    int f2c;
    char pad30[0x28];
    int scan;
    int count;
} RegionState;

#endif
