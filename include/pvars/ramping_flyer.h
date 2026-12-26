#ifndef PVARS_RAMPING_FLYER_H
#define PVARS_RAMPING_FLYER_H

#include "common.h"

struct Moby;

/*
 * Class 3413.
 * Its update: ramping_flyer_update.
 */
typedef struct RampingFlyerVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 speed;
    /* 0x10 */ struct Moby *target;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ f32 unk_18;
} RampingFlyerVars;

#endif /* PVARS_RAMPING_FLYER_H */
