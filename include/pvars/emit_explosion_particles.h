#ifndef PVARS_EMIT_EXPLOSION_PARTICLES_H
#define PVARS_EMIT_EXPLOSION_PARTICLES_H

#include "common.h"

/*
 * Class 5024.
 * Its update: follow_target_update.
 */
typedef struct EmitExplosionParticlesVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 pad_38[0x4];
    /* 0x3C */ void *unk_3C;
} EmitExplosionParticlesVars;

#endif /* PVARS_EMIT_EXPLOSION_PARTICLES_H */
