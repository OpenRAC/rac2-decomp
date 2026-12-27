#ifndef STRUCTS_SYSTEM_SWITCH_CACHED_DISC_ASSET_H
#define STRUCTS_SYSTEM_SWITCH_CACHED_DISC_ASSET_H

#include "common.h"

typedef struct {
    char pad[20];
    short current, active;
    char pad24[24];
    int sound;
    int slots[3];
} Cache;

#endif
