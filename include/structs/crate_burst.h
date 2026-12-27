#ifndef STRUCTS_CRATE_BURST_H
#define STRUCTS_CRATE_BURST_H

#include "common.h"
#include "structs/moby.h"

/* What a crate looks at when it is hit, and the burst that it makes. */

/* The hit message moby_get_hit returns. */
typedef struct {
    char pad00[0x24];
    int flags;                  /* 0x24: 0x1000000 a touch, 0x20000 detonates at once */
    char pad28[4];
    float f2C;                  /* 0x2C */
} CrateHit;

typedef struct {
    float position[4];          /* 0x00 */
    Moby *moby;            /* 0x10 */
    int f14;                    /* 0x14 */
    char pad18[4];
    float f1C;                  /* 0x1C */
    int f20;                    /* 0x20 */
    char pad24[0xC];
} __attribute__((aligned(16))) CrateBurst;

#endif
