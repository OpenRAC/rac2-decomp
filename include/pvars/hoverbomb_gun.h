#ifndef PVARS_HOVERBOMB_GUN_H
#define PVARS_HOVERBOMB_GUN_H

#include "common.h"

/*
 * Class 2651 (MOBY_CLASS_HOVERBOMB_GUN).
 * Its update: hoverbomb_gun_update.
 */
typedef struct HoverbombGunVars {
    /* 0x00 */ s32 shot;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 pad_0C[0x2];
    /* 0x0E */ s16 unk_0E;
} HoverbombGunVars;

#endif /* PVARS_HOVERBOMB_GUN_H */
