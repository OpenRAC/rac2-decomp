#ifndef PVARS_FADING_EFFECT_H
#define PVARS_FADING_EFFECT_H

#include "common.h"

/*
 * Its update: fading_effect_update.
 */
typedef struct FadingEffectVars {
    /* 0x00 */ u8 pad_00[0x36];
    /* 0x36 */ s16 unk_36;
} FadingEffectVars;

#endif /* PVARS_FADING_EFFECT_H */
