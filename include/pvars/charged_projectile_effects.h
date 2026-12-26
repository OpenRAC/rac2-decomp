#ifndef PVARS_CHARGED_PROJECTILE_EFFECTS_H
#define PVARS_CHARGED_PROJECTILE_EFFECTS_H

#include "common.h"

/*
 * Class 4496.
 * Its update: UpdateChargedProjectile, UpdateChargedProjectileEffects.
 */
typedef struct ChargedProjectileEffectsVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 pad_14[0x18];
    /* 0x2C */ s16 unk_2C;
} ChargedProjectileEffectsVars;

#endif /* PVARS_CHARGED_PROJECTILE_EFFECTS_H */
