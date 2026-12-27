#ifndef PVARS_MEGAROCKET_CANNON_H
#define PVARS_MEGAROCKET_CANNON_H

#include "common.h"
#include "structs/moby.h"

/*
 * Class 4100 (MOBY_CLASS_MEGAROCKET_CANNON).
 * Its update: megarocket_cannon_update.
 */
typedef struct MegarocketCannonVars {
    /* 0x00 */ Moby *slot;
    /* 0x04 */ s32 lock_timer;
    /* 0x08 */ f32 turn_rate;
    /* 0x0C */ s16 light;
    /* 0x0E */ s16 flash;
    /* 0x10 */ Moby *candidate;
    /* 0x14 */ s32 candidate_timer;
    /* 0x18 */ s16 aiming;
    /* 0x1A */ s16 charge;
    /* 0x1C */ f32 cooldown;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 sound;
    /* 0x28 */ s32 count_minus_one_28;
    /* 0x2C */ s32 count_minus_one_2C;
    /* 0x30 */ s32 charge_sound;
    /* 0x34 */ s32 mode;
} MegarocketCannonVars;

#endif /* PVARS_MEGAROCKET_CANNON_H */
