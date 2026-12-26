#ifndef PVARS_OSCILLATING_HEIGHT_H
#define PVARS_OSCILLATING_HEIGHT_H

#include "common.h"

/*
 * Class 2205.
 * Its update: oscillating_height_update.
 */
typedef struct OscillatingHeightVars {
    /* 0x00 */ s32 linked_moby;
    /* 0x04 */ f32 start_phase;
    /* 0x08 */ f32 base_z;
    /* 0x0C */ f32 phase;
} OscillatingHeightVars;

typedef char OscillatingHeightVarsSizeCheck[(sizeof(OscillatingHeightVars) == 0x10) ? 1 : -1];

#endif /* PVARS_OSCILLATING_HEIGHT_H */
