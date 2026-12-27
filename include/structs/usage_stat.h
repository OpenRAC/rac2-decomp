#ifndef STRUCTS_USAGE_STAT_H
#define STRUCTS_USAGE_STAT_H

#include "common.h"

/* How often a move, an item or a subtitle was used, and when. MoveUsage of rac1-decomp (GPL-3.0), with a full word for the time. */
typedef struct UsageStat {
    /* 0x0 */ u16 count;
    /* 0x2 */ u16 hold_frames; /* a subtitle that waits: how long the reason for it has lasted */
    /* 0x4 */ u32 last_time;
    /* 0x8 */ u32 level_mask; /* one bit for each level it was used on */
} UsageStat;

#endif /* STRUCTS_USAGE_STAT_H */
