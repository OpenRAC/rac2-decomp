#ifndef PVARS_ARANOS_PRISON_PULSING_TINT_H
#define PVARS_ARANOS_PRISON_PULSING_TINT_H

#include "common.h"

/*
 * Class 3424.
 * Its update: pulsing_tint_update.
 */
typedef struct AranosPrisonPulsingTintVars {
    /* 0x00 */ s32 moby_index;
    /* 0x04 */ f32 phase;
    /* 0x08 */ u8 pad_08[0x8];
} AranosPrisonPulsingTintVars;

typedef char AranosPrisonPulsingTintVarsSizeCheck[(sizeof(AranosPrisonPulsingTintVars) == 0x10) ? 1 : -1];

#endif /* PVARS_ARANOS_PRISON_PULSING_TINT_H */
