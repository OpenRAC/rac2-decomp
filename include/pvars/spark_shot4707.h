#ifndef PVARS_SPARK_SHOT4707_H
#define PVARS_SPARK_SHOT4707_H

#include "common.h"
#include "structs/moby.h"

struct Particle;

struct Moby;

/*
 * Class 4707.
 * Its update: spark_shot_update_l18.
 */
typedef struct SparkShot4707Vars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ struct Moby *owner;
    /* 0x14 */ u8 pad_14[0x8];
    /* 0x1C */ f32 height;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ struct Particle *child;
    /* 0x34 */ s32 lifetime;
} SparkShot4707Vars;

#endif /* PVARS_SPARK_SHOT4707_H */
