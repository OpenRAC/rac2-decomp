#ifndef STRUCTS_UI_GAUGE_UPDATE_FADE_COUNTERS_H
#define STRUCTS_UI_GAUGE_UPDATE_FADE_COUNTERS_H

#include "common.h"

/* Clamps the object's current value to its limit, then either raises the first of two
   byte counters below 8 (when the 0x7C level is 5 or more) or lowers the second, then the
   first, setting the 0x6C state to 1, or to -6 once both are 0. Its entry is eight bytes
   into the catalogued row, after a leftover store and a nop of the previous body. */
typedef struct {
    char pad00[0x08];
    int current;
    int *limit;
    char pad10[0x5C];
    int state;
    unsigned char counter[4];
    int clamped;
    char pad78[4];
    int level;
} Gauge;

#endif
