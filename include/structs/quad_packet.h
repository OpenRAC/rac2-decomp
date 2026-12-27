#ifndef STRUCTS_QUAD_PACKET_H
#define STRUCTS_QUAD_PACKET_H

#include "common.h"

/* A packet that draws one quad: the GS registers after its corners. */

typedef struct {
    u8 pad[0x70];
    long f70;
    long f78;
    long f80;
    long f88;
} QuadPacket;

#endif
