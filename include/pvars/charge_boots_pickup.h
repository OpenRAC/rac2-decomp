#ifndef PVARS_CHARGE_BOOTS_PICKUP_H
#define PVARS_CHARGE_BOOTS_PICKUP_H

#include "common.h"

/* Moby.state */
enum ChargeBootsPickupState {
    CHARGE_BOOTS_WAITS = 1
};

/*
 * Class 3696 (MOBY_CLASS_CHARGE_BOOTS).
 * Its update: charge_boots_pickup_update.
 */
typedef struct ChargeBootsPickupVars {
    /* 0x00 */ f32 phase[4];
    /* 0x10 */ f32 rate[4];
    /* 0x20 */ u8 pad_20[0xC];
    /* 0x2C */ s32 fade_timer;
    /* 0x30 */ f32 size[4];
    /* 0x40 */ s32 message_frames;
    /* 0x44 */ s32 message;
} ChargeBootsPickupVars;

#endif /* PVARS_CHARGE_BOOTS_PICKUP_H */
