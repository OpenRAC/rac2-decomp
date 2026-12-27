#ifndef PVARS_TIMED_EFFECT_H
#define PVARS_TIMED_EFFECT_H

#include "common.h"

/* How one ribbon of a TimedEffectVars looks: a bright core in a wider glow. A second strand sways around the first. */
typedef struct RibbonLook {
    /* 0x00 */ s32 core_color;
    /* 0x04 */ s32 glow_color;
    /* 0x08 */ s32 sway_core_color;
    /* 0x0C */ s32 sway_glow_color;
    /* 0x10 */ f32 core_width;
    /* 0x14 */ f32 glow_width;
    /* 0x18 */ f32 sway_core_width;
    /* 0x1C */ f32 sway_glow_width;
} RibbonLook;

/*
 * Class 2832.
 * Its update: timed_state_effect_update. Its points: rope_update_strand_points.
 */
typedef struct TimedEffectVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 route;
    /* 0x14 */ s32 blocks_route; /* its node of the route is closed while it lives */
    /* 0x18 */ s32 charge_time; /* state 2 */
    /* 0x1C */ s32 pulse_time; /* state 3: a bright pulse runs along the ribbons */
    /* 0x20 */ s32 rest_time; /* state 1 */
    /* 0x24 */ s32 timer;
    /* 0x28 */ s32 paths[4];
    /* 0x38 */ s32 point_count;
    /* 0x3C */ s32 flags;
    /* 0x40 */ RibbonLook look;
    /* 0x60 */ RibbonLook pulse_look;
    /* 0x80 */ s32 glow_texture;
    /* 0x84 */ f32 cycle;
    /* 0x88 */ f32 cycle_rate;
    /* 0x8C */ u8 pad_8C[0x4];
    /* 0x90 */ f32 jitter_scale;
    /* 0x94 */ f32 phase_a;
    /* 0x98 */ f32 rate;
    /* 0x9C */ s32 core_texture;
    /* 0xA0 */ f32 amplitude;
    /* 0xA4 */ f32 sway_scale;
    /* 0xA8 */ f32 phase_b;
    /* 0xAC */ f32 swell; /* the ribbons are wider near the object, with flag 4 */
    /* 0xB0 */ f32 swell_reach;
    /* 0xB4 */ u8 pad_B4[0x8];
    /* 0xBC */ s32 unk_BC;
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ u8 pad_C4[0x8];
    /* 0xCC */ f32 pulse_width;
    /* 0xD0 */ f32 side_offset;
    /* 0xD4 */ f32 radius;
    /* 0xD8 */ s32 handle;
    /* 0xDC */ s32 first_ribbon; /* in g_rope_strand_points */
    /* 0xE0 */ f32 origin[4];
} TimedEffectVars;

typedef char TimedEffectVarsSizeCheck[(sizeof(TimedEffectVars) == 0xF0) ? 1 : -1];

#endif /* PVARS_TIMED_EFFECT_H */
