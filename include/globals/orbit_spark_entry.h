#ifndef GLOBALS_ORBIT_SPARK_ENTRY_H
#define GLOBALS_ORBIT_SPARK_ENTRY_H
#include "common.h"

/* One entry of g_orbit_spark_records: sixteen 0xB0 byte records. */
typedef struct OrbitSparkEntry {
    /* 0x000 */ f32 unk_000[4];
    /* 0x010 */ f32 unk_010[4];
    /* 0x020 */ f32 unk_020[4];
    /* 0x030 */ f32 out[4];
    /* 0x040 */ f32 off[4];
    /* 0x050 */ f32 unk_050;
    /* 0x054 */ f32 unk_054;
    /* 0x058 */ f32 unk_058;
    /* 0x05C */ f32 f_5_c;
    /* 0x060 */ f32 unk_060;
    /* 0x064 */ f32 unk_064;
    /* 0x068 */ f32 unk_068;
    /* 0x06C */ f32 f_6_c;
    /* 0x070 */ f32 unk_070;
    /* 0x074 */ f32 unk_074;
    /* 0x078 */ f32 unk_078;
    /* 0x07C */ f32 f_7_c;
    /* 0x080 */ f32 unk_080;
    /* 0x084 */ f32 unk_084;
    /* 0x088 */ f32 unk_088;
    /* 0x08C */ f32 f_8_c;
    /* 0x090 */ f32 unk_090;
    /* 0x094 */ f32 unk_094;
    /* 0x098 */ void *unk_098;
    /* 0x09C */ void *w_9_c;
    /* 0x0A0 */ void *owner_a0;
    /* 0x0A4 */ u8 pad_0A4[0xC];
} OrbitSparkEntry;

#endif
