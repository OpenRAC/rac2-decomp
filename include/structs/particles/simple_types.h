#ifndef STRUCTS_PARTICLES_SIMPLE_TYPES_H
#define STRUCTS_PARTICLES_SIMPLE_TYPES_H

#include "common.h"

/* Particle.data of the types that request_store_result_and_advance.c updates. */

/* PARTICLE_FADING_TEXTURE */
typedef struct FadingTextureData {
    s32 alpha; /* 0x00: alpha at the start */
} FadingTextureData;

/* PARTICLE_SCALING */
typedef struct ScalingData {
    f32 velocity[4]; /* 0x00: 2 % less each frame */
    s32 end_color; /* 0x10 */
    s32 start_color;
    s16 size_growth; /* 0x18: how much is added to the size over the whole life, in thousands */
    s16 start_size;
    s32 life; /* 0x1C: frames */
} ScalingData;

/* PARTICLE_RISING_FADE and PARTICLE_GROWING_FADE */
typedef struct GrowingFadeData {
    s32 timer; /* 0x00: frames left; it fades in the last six */
    f32 growth; /* 0x04: added to the size each frame */
} GrowingFadeData;

/* PARTICLE_COLOR_BLEND */
typedef struct ColorBlendData {
    f32 velocity[4]; /* 0x00 */
    s32 end_color; /* 0x10 */
    s32 start_color;
    s32 life; /* 0x18: frames */
    f32 growth; /* 0x1C: added to the size each frame */
} ColorBlendData;

/* PARTICLE_SPARKLE */
typedef struct SparkleData {
    f32 velocity[4]; /* 0x00: 10 % less each frame */
    u8 pad_10[8];
    f32 blue; /* 0x18: rises to 0.225 */
    f32 alpha; /* 0x1C: goes down by 0.04 each frame */
} SparkleData;

/* PARTICLE_FLASH */
typedef struct FlashData {
    u8 pad_00[4];
    s32 fades_out; /* 0x04: 0 while it flares up for 10 frames, then 1 for 30 frames */
    s32 spin; /* 0x08: added to the spin each frame */
    f32 growth; /* 0x0C: the size is multiplied by it each frame */
    f32 rise; /* 0x10: added to the height each frame */
    s32 color; /* 0x14: without alpha */
} FlashData;

/* PARTICLE_PULSING and PARTICLE_GLOW_PULSE */
typedef struct PulseData {
    u8 pad_00[4];
    f32 alpha; /* 0x04: 0 to 1 */
    f32 turn; /* 0x08: 1 is a full turn */
    f32 direction; /* 0x0C: above 0 it gets brighter; the sign changes at the top */
    f32 velocity[4]; /* 0x10 */
} PulseData;

/* PARTICLE_STREAK */
typedef struct StreakData {
    f32 end[4]; /* 0x00: the other end of the streak */
    f32 velocity[4]; /* 0x10: [3] is taken from the alpha each frame */
} StreakData;

/* PARTICLE_COLOR_RAMP */
typedef struct ColorRampData {
    f32 velocity[4]; /* 0x00 */
    s32 timer; /* 0x10: frames left */
    s32 life; /* 0x14 */
    s32 alpha; /* 0x18: alpha at the start */
} ColorRampData;

/* PARTICLE_FOLLOWING_GLOW */
typedef struct FollowingGlowData {
    struct Moby *owner; /* 0x00 */
    f32 alpha;
    f32 alpha_step; /* 0x08: added each frame; the sign changes at the top */
    f32 turn; /* 0x0C: 1 is a full turn */
    f32 red; /* 0x10: the three colours go down to 0 */
    f32 green;
    f32 blue;
} FollowingGlowData;

#endif /* STRUCTS_PARTICLES_SIMPLE_TYPES_H */
