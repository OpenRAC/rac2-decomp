#ifndef PVARS_CHARGING_WEAPON_H
#define PVARS_CHARGING_WEAPON_H

#include "common.h"

/*
 * Class 3784 (MOBY_CLASS_ZODIAC).
 * Its update: charging_weapon_update.
 */
typedef struct ChargingWeaponVars {
    /* 0x00 */ s32 cooldown;
    /* 0x04 */ s32 charging_weapon_initial;
    /* 0x08 */ s32 timer_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 timer_10;
    /* 0x14 */ s32 is_charging;
    /* 0x18 */ s32 rumble;
    /* 0x1C */ s32 charge_frames;
} ChargingWeaponVars;

#endif /* PVARS_CHARGING_WEAPON_H */
