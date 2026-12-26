#ifndef PVARS_MUSEUM_EFFECT_H
#define PVARS_MUSEUM_EFFECT_H

#include "common.h"

/*
 * Class 4882.
 * Its update: museum_exhibit_update.
 */
typedef struct MuseumEffectVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ void *holder;
    /* 0x54 */ u8 pad_54[0x8];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ u8 pad_60[0x10];
} MuseumEffectVars;

typedef char MuseumEffectVarsSizeCheck[(sizeof(MuseumEffectVars) == 0x70) ? 1 : -1];

#endif /* PVARS_MUSEUM_EFFECT_H */
