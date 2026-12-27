#ifndef PVARS_STREAK_EFFECT_H
#define PVARS_STREAK_EFFECT_H

#include "common.h"

/*
 * Its update: streak_effect_update.
 */
typedef struct StreakEffectVars {
    /* 0x000 */ u8 pad_000[0x12];
    /* 0x012 */ s16 unk_012;
    /* 0x014 */ s32 unk_014;
    /* 0x018 */ u8 pad_018[0x608];
    /* 0x620 */ s32 unk_620;
} StreakEffectVars;

#endif /* PVARS_STREAK_EFFECT_H */
