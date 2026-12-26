#ifndef PVARS_CHARGE_BOOTS_PICKUP_H
#define PVARS_CHARGE_BOOTS_PICKUP_H

#include "common.h"

/*
 * Class 3696 (MOBY_CLASS_CHARGE_BOOTS).
 * Its update: charge_boots_pickup_update.
 */
typedef struct ChargeBootsPickupVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 pad_20[0xC];
    /* 0x2C */ s32 fade_timer;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ s32 message_frames;
    /* 0x44 */ s32 message;
} ChargeBootsPickupVars;

#endif /* PVARS_CHARGE_BOOTS_PICKUP_H */
