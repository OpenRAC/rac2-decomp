#ifndef PVARS_SPARK_BURST2_H
#define PVARS_SPARK_BURST2_H

#include "common.h"

/*
 * Class 3652.
 * Its update: spark_l04_burst_update.
 */
typedef struct SparkBurst2Vars {
    /* 0x00 */ f32 unk_00[4];
    /* 0x10 */ u8 pad_10[0x10];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ u8 pad_30[0x10];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ void *linked;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ u16 unk_50;
    /* 0x52 */ u8 pad_52[0x2];
    /* 0x54 */ u8 unk_54;
    /* 0x55 */ u8 unk_55;
    /* 0x56 */ u8 unk_56;
    /* 0x57 */ u8 pad_57[0x1];
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
} SparkBurst2Vars;

#endif /* PVARS_SPARK_BURST2_H */
