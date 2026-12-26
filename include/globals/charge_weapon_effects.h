#ifndef GLOBALS_CHARGE_WEAPON_EFFECTS_H
#define GLOBALS_CHARGE_WEAPON_EFFECTS_H
#include "common.h"

/* The record of g_charge_weapon_effects: struct. */
typedef struct ChargeWeaponEffects {
    /* 0x000 */ s32 active;
    /* 0x004 */ u8 pad_004[0x18];
    /* 0x01C */ f32 reticle;
} ChargeWeaponEffects;

#endif
