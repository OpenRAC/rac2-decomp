#ifndef PVARS_MUSEUM_EFFECT_H
#define PVARS_MUSEUM_EFFECT_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct MuseumEffectVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ void *holder;
    /* 0x54 */ u8 pad_54[0x8];
    /* 0x5C */ s32 unk_5C;
} MuseumEffectVars;

#endif /* PVARS_MUSEUM_EFFECT_H */
