#ifndef PVARS_SPARK_BURST2_H
#define PVARS_SPARK_BURST2_H

#include "common.h"

struct Moby;

/*
 * Class 3652.
 * Its update: spark_burst_update_l04.
 */
typedef struct SparkBurst2Vars {
    /* 0x00 */ f32 last_position[4];
    /* 0x10 */ u8 pad_10[0x10];
    /* 0x20 */ f32 explosion_position[4];
    /* 0x30 */ u8 pad_30[0x10];
    /* 0x40 */ s32 parent_moby;
    /* 0x44 */ s32 owner;
    /* 0x48 */ struct Moby *linked;
    /* 0x4C */ f32 grow;
    /* 0x50 */ u16 saved_flags;
    /* 0x52 */ u8 pad_52[0x2];
    /* 0x54 */ u8 color_red;
    /* 0x55 */ u8 color_green;
    /* 0x56 */ u8 color_blue;
    /* 0x57 */ u8 pad_57[0x1];
    /* 0x58 */ f32 fade;
    /* 0x5C */ f32 grow_speed;
} SparkBurst2Vars;

#endif /* PVARS_SPARK_BURST2_H */
