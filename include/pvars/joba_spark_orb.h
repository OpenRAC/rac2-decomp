#ifndef PVARS_JOBA_SPARK_ORB_H
#define PVARS_JOBA_SPARK_ORB_H

#include "common.h"

struct Particle;

/*
 * Classes 4330, 4492.
 * Its update: spark_orb_update.
 */
typedef struct JobaSparkOrbVars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ struct Particle *child_04;
    /* 0x08 */ struct Particle *child_08;
    /* 0x0C */ s32 timer_0C;
    /* 0x10 */ s32 spark_count;
    /* 0x14 */ s32 timer_14;
    /* 0x18 */ f32 alpha;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 points[8][4];
} JobaSparkOrbVars;

typedef char JobaSparkOrbVarsSizeCheck[(sizeof(JobaSparkOrbVars) == 0xA0) ? 1 : -1];

#endif /* PVARS_JOBA_SPARK_ORB_H */
