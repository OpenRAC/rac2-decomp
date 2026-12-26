#ifndef PVARS_EMIT_EXPLOSION_PARTICLES_H
#define PVARS_EMIT_EXPLOSION_PARTICLES_H

#include "common.h"

/*
 * Class 5024.
 * Its update: follow_target_update.
 */
typedef struct EmitExplosionParticlesVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s16 timer;
    /* 0x06 */ u8 pad_06[0xE];
    /* 0x14 */ f32 spread;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ s32 smoke_count;
    /* 0x24 */ s32 spark_count;
    /* 0x28 */ s32 flash_count;
    /* 0x2C */ s32 debris_count;
    /* 0x30 */ s32 ring_count;
    /* 0x34 */ s32 has_sound;
    /* 0x38 */ u8 pad_38[0x4];
    /* 0x3C */ void *target;
} EmitExplosionParticlesVars;

#endif /* PVARS_EMIT_EXPLOSION_PARTICLES_H */
