#ifndef PVARS_MINITURRET_GLOVE_H
#define PVARS_MINITURRET_GLOVE_H

#include "common.h"

/*
 * Class 3162 (MOBY_CLASS_MINITURRET_GLOVE).
 * Its update: miniturret_l00_glove_update.
 */
typedef struct MiniturretGloveVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 normal[4];
    /* 0x20 */ s32 timer;
    /* 0x24 */ s32 has_hit;
} MiniturretGloveVars;

#endif /* PVARS_MINITURRET_GLOVE_H */
