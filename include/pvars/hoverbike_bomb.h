#ifndef PVARS_HOVERBIKE_BOMB_H
#define PVARS_HOVERBIKE_BOMB_H

#include "common.h"

/*
 * Class 2679 (MOBY_CLASS_HOVERBIKE_RACE_BOMB).
 * Its update: hoverbike_bomb_update.
 */
typedef struct HoverbikeBombVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 velocity_z;
    /* 0x0C */ f32 gravity;
} HoverbikeBombVars;

#endif /* PVARS_HOVERBIKE_BOMB_H */
