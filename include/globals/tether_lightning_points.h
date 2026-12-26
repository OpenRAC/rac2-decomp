#ifndef GLOBALS_TETHER_LIGHTNING_POINTS_H
#define GLOBALS_TETHER_LIGHTNING_POINTS_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tether_lightning_points: Hdr5 p points. */
typedef struct TetherLightningPoints {
    /* 0x000 */ VecQuad hdr;
    /* 0x010 */ VecQuad unk_010[4];
} TetherLightningPoints;

#endif
