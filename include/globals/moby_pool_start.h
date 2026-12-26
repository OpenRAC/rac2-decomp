#ifndef GLOBALS_MOBY_POOL_START_H
#define GLOBALS_MOBY_POOL_START_H
#include "common.h"

/* One entry of g_moby_pool_start: base of moby instances. */
typedef struct MobyPoolStart {
    /* 0x000 */ u8 pad_000[0x28];
    /* 0x028 */ void *previous;
} MobyPoolStart;

#endif
