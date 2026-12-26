#ifndef PVARS_CHARGED_PROJECTILE_EFFECTS_H
#define PVARS_CHARGED_PROJECTILE_EFFECTS_H

#include "structs/vector.h"
#include "common.h"

/*
 * Class 4496.
 * Its update: UpdateChargedProjectile, UpdateChargedProjectileEffects.
 */
typedef struct ChargedProjectileEffectsVars {
    /* 0x00 */ Vec4 velocity;
    /* 0x10 */ s32 charge;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 pad_18[0x14];
    /* 0x2C */ s16 light;
    /* 0x2E */ s16 triggered;
} ChargedProjectileEffectsVars;

#endif /* PVARS_CHARGED_PROJECTILE_EFFECTS_H */
