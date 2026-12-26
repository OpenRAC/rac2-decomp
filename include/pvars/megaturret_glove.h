#ifndef PVARS_MEGATURRET_GLOVE_H
#define PVARS_MEGATURRET_GLOVE_H

#include "common.h"

/*
 * Class 2661 (MOBY_CLASS_MEGATURRET_GLOVE).
 * Its update: megaturret_glove_update.
 */
typedef struct MegaturretGloveVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 aim_point[4];
    /* 0x20 */ s32 trace_delay;
    /* 0x24 */ s32 has_hit;
} MegaturretGloveVars;

#endif /* PVARS_MEGATURRET_GLOVE_H */
