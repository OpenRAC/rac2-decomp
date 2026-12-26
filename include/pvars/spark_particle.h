#ifndef PVARS_SPARK_PARTICLE_H
#define PVARS_SPARK_PARTICLE_H

#include "common.h"

/*
 * Class 122.
 * Its update: spark_particle_update.
 */
typedef struct SparkParticleVars {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ f32 spin[2];
    /* 0x18 */ s16 timer;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ f32 scale;
    /* 0x20 */ s32 mode;
} SparkParticleVars;

#endif /* PVARS_SPARK_PARTICLE_H */
