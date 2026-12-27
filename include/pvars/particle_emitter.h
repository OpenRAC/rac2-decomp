#ifndef PVARS_PARTICLE_EMITTER_H
#define PVARS_PARTICLE_EMITTER_H

#include "common.h"

/*
 * Class 760.
 * Its update: particle_emitter_update_l04.
 */
typedef struct ParticleEmitterVars {
    /* 0x00 */ s16 first;
    /* 0x02 */ s16 count;
    /* 0x04 */ s32 box;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ u8 pad_18[0x4];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ f32 spark_speed;
    /* 0x24 */ f32 spark_size_min;
    /* 0x28 */ f32 spark_size_max;
    /* 0x2C */ s16 spark_alpha_min;
    /* 0x2E */ s16 spark_alpha_max;
    /* 0x30 */ s32 spark_life_min;
    /* 0x34 */ s32 spark_life_max;
    /* 0x38 */ s32 color;
    /* 0x3C */ u8 unk_3C;
    /* 0x3D */ u8 green;
    /* 0x3E */ u8 blue;
    /* 0x3F */ u8 unk_3F;
    /* 0x40 */ s16 simple_count;
    /* 0x42 */ s16 makes_sparks;
    /* 0x44 */ f32 speed_min;
    /* 0x48 */ f32 link_radius;
    /* 0x4C */ f32 size_min;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ u8 pad_54[0xC];
} ParticleEmitterVars;

typedef char ParticleEmitterVarsSizeCheck[(sizeof(ParticleEmitterVars) == 0x60) ? 1 : -1];

#endif /* PVARS_PARTICLE_EMITTER_H */
