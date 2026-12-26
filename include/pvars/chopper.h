#ifndef PVARS_CHOPPER_H
#define PVARS_CHOPPER_H

#include "common.h"

struct Moby;

/*
 * Classes 2169 (MOBY_CLASS_CHOPPER), 2806 (MOBY_CLASS_MULTI_STAR).
 * Its update: chopper_update.
 */
typedef struct ChopperVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ struct Moby *target_14;
    /* 0x18 */ struct Moby *target_18;
    /* 0x1C */ s16 timer_1C;
    /* 0x1E */ s16 timer_1E;
} ChopperVars;

#endif /* PVARS_CHOPPER_H */
