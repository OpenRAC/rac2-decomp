#ifndef PVARS_SPACE_DEBRIS_H
#define PVARS_SPACE_DEBRIS_H

#include "common.h"

/*
 * Classes 2387, 2388, 2389, 2390, 2417.
 * Its update: space_debris_update_piece.
 */
typedef struct SpaceDebrisVars {
    /* 0x00 */ f32 spin_x;
    /* 0x04 */ f32 spin_y;
    /* 0x08 */ f32 spin_z;
    /* 0x0C */ f32 life;
    /* 0x10 */ f32 velocity[4];
} SpaceDebrisVars;

#endif /* PVARS_SPACE_DEBRIS_H */
