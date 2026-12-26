#ifndef PVARS_SIBERIUS_BEAM_H
#define PVARS_SIBERIUS_BEAM_H

#include "common.h"

/*
 * Class 3624.
 * Its update: beam_update.
 */
typedef struct SiberiusBeamVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 end_offset[4];
    /* 0x20 */ void *support;
    /* 0x24 */ f32 strength;
    /* 0x28 */ f32 angle;
    /* 0x2C */ f32 distance;
} SiberiusBeamVars;

#endif /* PVARS_SIBERIUS_BEAM_H */
