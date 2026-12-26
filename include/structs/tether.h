#ifndef STRUCTS_TETHER_H
#define STRUCTS_TETHER_H
#include "common.h"
#include "structs/vector.h"

/* A jagged bolt at one end of the tether. The first point stays where the bolt starts. */
typedef struct TetherBolt {
    /* 0x00 */ VecQuad points[5];
} TetherBolt;

/* The same table read from one vector earlier: points[n] is the point before TetherBolt.points[n + 1]. */
typedef struct TetherBoltBefore {
    /* 0x00 */ VecQuad before;
    /* 0x10 */ VecQuad points[4];
} TetherBoltBefore;

#endif
