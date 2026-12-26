#ifndef PVARS_MEGAROCKET_CANNON_H
#define PVARS_MEGAROCKET_CANNON_H

#include "common.h"

/*
 * Class 4100 (MOBY_CLASS_MEGAROCKET_CANNON).
 * Its update: megarocket_cannon_update.
 */
typedef struct MegarocketCannonVars {
    /* 0x00 */ s32 slot;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ f32 turn_rate;
    /* 0x0C */ u8 pad_0C[0xE];
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ u8 pad_1C[0xC];
    /* 0x28 */ s32 count_minus_one_28;
    /* 0x2C */ s32 count_minus_one_2C;
    /* 0x30 */ u8 pad_30[0x4];
    /* 0x34 */ s32 mode;
} MegarocketCannonVars;

#endif /* PVARS_MEGAROCKET_CANNON_H */
