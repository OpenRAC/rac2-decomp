#ifndef PVARS_SWEEPING_BEAM_H
#define PVARS_SWEEPING_BEAM_H

#include "common.h"

/*
 * Class 4014 (MOBY_CLASS_SWEEPING_BEAM).
 * Its update: sweeping_beam_update.
 */
typedef struct SweepingBeamVars {
    /* 0x00 */ s32 index;
    /* 0x04 */ f32 phase;
    /* 0x08 */ u8 *objects[2];
    /* 0x10 */ f32 start[4];
    /* 0x20 */ f32 end[4];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 heights[3];
    /* 0x40 */ f32 width;
    /* 0x44 */ f32 length;
    /* 0x48 */ s32 sound;
} SweepingBeamVars;

#endif /* PVARS_SWEEPING_BEAM_H */
