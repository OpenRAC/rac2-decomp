#ifndef GLOBALS_FOLLOWER_TUNING_ENTRY_H
#define GLOBALS_FOLLOWER_TUNING_ENTRY_H
#include "common.h"

/* One entry of g_follower_tuning_table: tuning records indexed. */
typedef struct FollowerTuningEntry {
    /* 0x000 */ f32 lim;
    /* 0x004 */ u8 pad_004[0x2C];
    /* 0x030 */ f32 unk_030[4];
    /* 0x040 */ u8 pad_040[0x40];
} FollowerTuningEntry;

#endif
