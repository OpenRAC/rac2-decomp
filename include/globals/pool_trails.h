#ifndef GLOBALS_POOL_TRAILS_H
#define GLOBALS_POOL_TRAILS_H
#include "common.h"

/* One entry of g_spark_slot_pool_l00: 12 records. */
typedef struct PoolTrails {
    /* 0x000 */ u8 pad_000[0x8C];
    /* 0x08C */ s32 field_8_c;
    /* 0x090 */ u8 pad_090[0x10];
} PoolTrails;

#endif
