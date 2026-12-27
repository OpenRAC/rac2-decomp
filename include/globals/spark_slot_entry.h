#ifndef GLOBALS_SPARK_SLOT_ENTRY_H
#define GLOBALS_SPARK_SLOT_ENTRY_H

struct Moby;
#include "common.h"
#include "structs/vector.h"

/* One entry of g_spark_slot_records: thirty 0xA0 byte records. */
typedef struct SparkSlotEntry {
    /* 0x000 */ f32 out0[4];
    /* 0x010 */ f32 out1[4];
    /* 0x020 */ VecQuad start;
    /* 0x030 */ VecQuad pos;
    /* 0x040 */ f32 ang0[3];
    /* 0x04C */ f32 rate0[3];
    /* 0x058 */ f32 amp0[3];
    /* 0x064 */ f32 ang1[3];
    /* 0x070 */ f32 rate1[3];
    /* 0x07C */ f32 amp1[3];
    /* 0x088 */ s32 life;
    /* 0x08C */ char *owner;
    /* 0x090 */ struct Moby *target;
    /* 0x094 */ s32 time;
    /* 0x098 */ s32 duration;
    /* 0x09C */ s32 hit;
} SparkSlotEntry;

#endif
