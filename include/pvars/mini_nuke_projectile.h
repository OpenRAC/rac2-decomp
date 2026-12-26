#ifndef PVARS_MINI_NUKE_PROJECTILE_H
#define PVARS_MINI_NUKE_PROJECTILE_H

#include "common.h"

/*
 * Class 3079 (MOBY_CLASS_MINI_NUKE_PROJECTILE).
 * Its update: mini_nuke_projectile_update.
 */
typedef struct MiniNukeProjectileVars {
    /* 0x00 */ f32 unk_00[4];
    /* 0x10 */ f32 spin_10;
    /* 0x14 */ f32 spin_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 timer[4];
    /* 0x30 */ s32 shooter;
    /* 0x34 */ s32 effect_slot;
} MiniNukeProjectileVars;

#endif /* PVARS_MINI_NUKE_PROJECTILE_H */
