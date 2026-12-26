#ifndef PVARS_SLIDING_PLATFORM_H
#define PVARS_SLIDING_PLATFORM_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 2581.
 * Its update: sliding_l02_platform_update.
 */
typedef struct SlidingPlatformVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ void *actor_10;
    /* 0x14 */ void *actor_14;
    /* 0x18 */ void *actor_18;
    /* 0x1C */ struct Moby *child;
    /* 0x20 */ s16 timer_20;
    /* 0x22 */ s16 timer_22;
    /* 0x24 */ u8 pad_24[0xC];
} SlidingPlatformVars;

typedef char SlidingPlatformVarsSizeCheck[(sizeof(SlidingPlatformVars) == 0x30) ? 1 : -1];

#endif /* PVARS_SLIDING_PLATFORM_H */
