#ifndef PVARS_SMOKE_EMITTER_H
#define PVARS_SMOKE_EMITTER_H

#include "common.h"

/*
 * Class 2829.
 * Its update: smoke_emitter_update.
 */
typedef struct SmokeEmitterVars {
    /* 0x00 */ f32 rate_start; /* 0x00 */
    /* 0x04 */ f32 rate_end; /* 0x04 */
    /* 0x08 */ f32 accum; /* 0x08 */
    /* 0x0C */ f32 trigger; /* 0x0C */
    /* 0x10 */ s32 size; /* 0x10 */
    /* 0x14 */ s32 total; /* 0x14 */
    /* 0x18 */ s32 reset; /* 0x18 */
    /* 0x1C */ s32 remaining; /* 0x1C */
    /* 0x20 */ f32 spread[3]; /* 0x20 */
    /* 0x2C */ f32 rotation; /* 0x2C */
    /* 0x30 */ s32 color[4]; /* 0x30 */
    /* 0x40 */ f32 life_min[2]; /* 0x40 */
    /* 0x48 */ f32 life_max[2]; /* 0x48 */
    /* 0x50 */ s32 entry; /* 0x50 */
} SmokeEmitterVars;

#endif /* PVARS_SMOKE_EMITTER_H */
