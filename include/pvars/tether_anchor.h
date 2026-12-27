#ifndef PVARS_TETHER_ANCHOR_H
#define PVARS_TETHER_ANCHOR_H

#include "common.h"

/*
 * Class 2731, 2732 (MOBY_CLASS_TETHER_ANCHOR).
 * Its update: tether_anchor_update.
 */
typedef struct TetherAnchorVars {
    /* 0x00 */ f32 origin[4];
    /* 0x10 */ f32 position;
    /* 0x14 */ f32 velocity;
    /* 0x18 */ f32 angle;
} TetherAnchorVars;

#endif /* PVARS_TETHER_ANCHOR_H */
