#ifndef GLOBALS_TRAIL_PARTICLE_SETTINGS_H
#define GLOBALS_TRAIL_PARTICLE_SETTINGS_H
#include "common.h"

/* The record of g_trail_particle_settings: ParticleSettings trail spawn. */
typedef struct TrailParticleSettings {
    /* 0x000 */ s32 *color_range;
    /* 0x004 */ s16 *size_range;
    /* 0x008 */ s16 *frame_range;
    /* 0x00C */ u32 unknown0_C;
    /* 0x010 */ s32 frame_count;
    /* 0x014 */ f32 speed;
} TrailParticleSettings;

#endif
