#ifndef GLOBALS_POOL_PARTICLES_H
#define GLOBALS_POOL_PARTICLES_H
#include "common.h"

/* One entry of g_glow_ring_entries_l00: 64 records. */
typedef struct PoolParticles {
    /* 0x000 */ f32 direction[3];
    /* 0x00C */ f32 unk_0_C;
    /* 0x010 */ void *owner;
    /* 0x014 */ f32 length;
    /* 0x018 */ s32 timer;
    /* 0x01C */ s32 life;
    /* 0x020 */ f32 unk_020;
    /* 0x024 */ s32 unk_024;
    /* 0x028 */ f32 side;
    /* 0x02C */ f32 unk_2_C;
} PoolParticles;

#endif
