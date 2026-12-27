#ifndef PVARS_ANIMATED_POINT_LIGHT_H
#define PVARS_ANIMATED_POINT_LIGHT_H

#include "common.h"
#include "structs/vector.h"

struct Moby;

/* How one colour of the light goes up and down, in hundredths; rise and fall are for each frame. */
typedef struct LightCycle {
    /* 0x00 */ u8 initial;
    /* 0x01 */ u8 maximum;
    /* 0x02 */ u8 minimum;
    /* 0x03 */ u8 rise;
    /* 0x04 */ u8 fall;
} LightCycle;

/*
 * Class 639.
 * Its update: UpdateAnimatedPointLight.
 * In the lists of four, 0 to 2 are for red, green and blue and 3 is for the radius.
 */
typedef struct AnimatedPointLightVars {
    /* 0x00 */ Vec4 offset; /* w keeps a copy of flags */
    /* 0x10 */ Vec4 origin; /* w is the delay before the light starts, a byte */
    /* 0x20 */ struct Moby *parent;
    /* 0x24 */ u8 intensity;
    /* 0x25 */ LightCycle color[3];
    /* 0x34 */ f32 initial_radius;
    /* 0x38 */ f32 maximum_radius;
    /* 0x3C */ f32 minimum_radius;
    /* 0x40 */ f32 radius_rise;
    /* 0x44 */ f32 radius_fall;
    /* 0x48 */ s32 lifetime; /* -1: no end */
    /* 0x4C */ u32 flags;
    /* 0x50 */ s32 light; /* its row in the table of lights, or -1 */
    /* 0x54 */ f32 rgb[3];
    /* 0x60 */ f32 radius;
    /* 0x64 */ s32 parent_index;
    /* 0x68 */ u8 hold[4]; /* how long it stays at the top */
    /* 0x6C */ u16 interval[4]; /* when it starts again; 0: never */
    /* 0x74 */ u16 timer[4];
    /* 0x7C */ u8 delay[4];
} AnimatedPointLightVars;

/* What moby_spawn_template_effect makes such a light from. */
typedef struct LightTemplate {
    /* 0x00 */ Vec4 offset;
    /* 0x10 */ u8 intensity;
    /* 0x11 */ LightCycle color[3];
    /* 0x20 */ f32 initial_radius;
    /* 0x24 */ f32 maximum_radius;
    /* 0x28 */ f32 minimum_radius;
    /* 0x2C */ f32 radius_rise;
    /* 0x30 */ f32 radius_fall;
    /* 0x34 */ s32 lifetime;
    /* 0x38 */ u32 flags;
    /* 0x3C */ u8 draw_dist;
    /* 0x3D */ u8 color_hold[3];
    /* 0x40 */ u16 color_interval[3];
    /* 0x46 */ u16 radius_interval;
    /* 0x48 */ u8 radius_hold;
    /* 0x49 */ u8 delay;
} LightTemplate;

#endif /* PVARS_ANIMATED_POINT_LIGHT_H */
