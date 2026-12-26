#ifndef PVARS_FADING_SCALED_H
#define PVARS_FADING_SCALED_H

#include "common.h"

/*
 * Class 1427.
 * Its update: fading_scaled_moby_update.
 */
typedef struct FadingScaledVars {
    /* 0x00 */ f32 scroll;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ s32 timer;
    /* 0x0C */ f32 alpha;
} FadingScaledVars;

#endif /* PVARS_FADING_SCALED_H */
