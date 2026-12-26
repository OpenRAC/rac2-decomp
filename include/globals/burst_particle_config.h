#ifndef GLOBALS_BURST_PARTICLE_CONFIG_H
#define GLOBALS_BURST_PARTICLE_CONFIG_H
#include "common.h"

/* The record of g_burst_particle_config: ParticleConfig. */
typedef struct BurstParticleConfig {
    /* 0x000 */ s32 color;
    /* 0x004 */ s32 color2;
    /* 0x008 */ s32 alt_color;
    /* 0x00C */ s32 alt_color2;
    /* 0x010 */ f32 unk_010[2];
    /* 0x018 */ f32 unk_018[2];
    /* 0x020 */ f32 unk_020[2];
    /* 0x028 */ f32 radial_div;
    /* 0x02C */ f32 vertical_div;
    /* 0x030 */ s32 count;
    /* 0x034 */ f32 height;
    /* 0x038 */ f32 radial_speed;
    /* 0x03C */ f32 vertical_speed;
    /* 0x040 */ f32 outer;
    /* 0x044 */ f32 inner;
    /* 0x048 */ f32 vel_w;
    /* 0x04C */ f32 acc_w;
} BurstParticleConfig;

#endif
