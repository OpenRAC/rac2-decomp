#ifndef PVARS_CHARGED_BEAM_WEAPON_H
#define PVARS_CHARGED_BEAM_WEAPON_H

#include "common.h"
#include "structs/moby_blocks.h"

/*
 * Class 1482 (MOBY_CLASS_PLASMA_STORM).
 * Its update: charged_beam_weapon_update.
 */
typedef struct ChargedBeamWeaponVars {
    /* 0x00 */ f32 cooldown;
    /* 0x04 */ s32 handle;
    /* 0x08 */ void *ammo_moby;
    /* 0x0C */ f32 charge;
    /* 0x10 */ f32 glow_phase;
    /* 0x14 */ u8 pad_14[0xC];
    /* 0x20 */ Manipulator barrel;
} ChargedBeamWeaponVars;

#endif /* PVARS_CHARGED_BEAM_WEAPON_H */
