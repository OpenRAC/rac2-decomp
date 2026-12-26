#ifndef PVARS_BOUNCER_H
#define PVARS_BOUNCER_H

#include "common.h"

/*
 * Classes 3604 (MOBY_CLASS_BOUNCER), 3742 (MOBY_CLASS_HEAVY_BOUNCER).
 * Its update: bouncer_update.
 */
typedef struct BouncerVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 owner[4];
    /* 0x20 */ f32 was_running;
    /* 0x24 */ s32 will_hit;
    /* 0x28 */ s32 handle;
    /* 0x2C */ s32 timer;
} BouncerVars;

#endif /* PVARS_BOUNCER_H */
