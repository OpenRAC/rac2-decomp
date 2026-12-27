#ifndef STRUCTS_LEVELS_DEBRIS_SPAWN_PIECE_H
#define STRUCTS_LEVELS_DEBRIS_SPAWN_PIECE_H

#include "common.h"

typedef struct DebrisHeader {
    char pad[0x20];
    unsigned char initialized;
    char pad21[3];
    char *definition;
    int field28;
    float scale;
    unsigned char alpha, flags;
} DebrisHeader;

#endif
