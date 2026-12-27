#ifndef GLOBALS_POOL_EFFECT_SLOTS_H
#define GLOBALS_POOL_EFFECT_SLOTS_H
#include "common.h"

struct Moby;

/* One entry of g_pool_effect_slots: three effect slots. */
typedef struct PoolEffectSlots {
    /* 0x000 */ f32 offset[4];
    /* 0x010 */ f32 rotation[4];
    /* 0x020 */ f32 origin[4];
    /* 0x030 */ f32 position[4];
    /* 0x040 */ f32 angle[3];
    /* 0x04C */ f32 speed[3];
    /* 0x058 */ f32 amplitude[3];
    /* 0x064 */ f32 angle2[3];
    /* 0x070 */ f32 speeds[3];
    /* 0x07C */ f32 amplitude2[3];
    /* 0x088 */ s32 fade;
    /* 0x08C */ void *owner;
    /* 0x090 */ struct Moby *object;
    /* 0x094 */ s32 timer;
    /* 0x098 */ s32 duration;
    /* 0x09C */ s32 expired;
} PoolEffectSlots;

#endif
