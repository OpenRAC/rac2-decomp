#ifndef PVARS_MINIROCKET_TUBE_H
#define PVARS_MINIROCKET_TUBE_H

#include "common.h"

/*
 * Class 1487 (MOBY_CLASS_MINIROCKET_TUBE).
 * Its update: minirocket_tube_update.
 */
typedef struct MinirocketTubeVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 target;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ f32 turn_rate;
} MinirocketTubeVars;

#endif /* PVARS_MINIROCKET_TUBE_H */
