#ifndef PVARS_GLOW_H
#define PVARS_GLOW_H

#include "common.h"

/*
 * Class 358.
 * Its update: glow_fade_update.
 */
typedef struct GlowVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ u32 unk_50;
} GlowVars;

#endif /* PVARS_GLOW_H */
