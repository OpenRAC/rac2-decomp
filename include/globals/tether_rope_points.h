#ifndef GLOBALS_TETHER_ROPE_POINTS_H
#define GLOBALS_TETHER_ROPE_POINTS_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_l11_rope_points: Hdr5 points per rope. */
typedef struct TetherRopePoints {
    /* 0x000 */ VecQuad hdr;
    /* 0x010 */ VecQuad unk_010[4];
} TetherRopePoints;

#endif
