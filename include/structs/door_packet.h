#ifndef STRUCTS_DOOR_PACKET_H
#define STRUCTS_DOOR_PACKET_H

#include "common.h"

/* The packet that draws a door's force field. */

/* Three 0x90-byte quad packets (the RAC1 layout: four positions, four colours,
   eight UVs, then tag, TEX0, TEX1 and ALPHA register words). */
typedef struct {
    u8 header[0x40];
    unsigned int colour[4];
    float uv[8];
    unsigned long tag, tex0, tex1, alpha;
} DoorPacket;

#endif
