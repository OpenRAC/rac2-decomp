#ifndef STRUCTS_PARTICLE_H
#define STRUCTS_PARTICLE_H

#include "common.h"

/*
 * A particle: 64 bytes. The first half is the same for every type. The second half is the type's
 * own data; each update function reads it through its own struct. The shape and most names are
 * rac1-decomp's (include/structs/particle.h, GPL-3.0); every named offset is read by RAC2's own
 * particle code (docs/research/shared-with-rac1.md).
 */
typedef struct Particle {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 shape; /* how it is drawn; 0 faces the camera (rac1-decomp's meaning, assumed) */
    /* 0x02 */ u8 texture; /* from the type's texture table */
    /* 0x03 */ u8 blend; /* PARTICLE_BLENDS or PARTICLE_ADDS */
    /* 0x04 */ s32 color; /* RGBA, alpha in the top byte */
    /* 0x08 */ u8 spin; /* rotation, 256 to a turn */
    /* 0x09 */ u8 draw_range; /* PARTICLE_DRAW_RANGE */
    /* 0x0A */ s16 timer; /* frames left; a few types count up */
    /* 0x0C */ f32 size;
    /* 0x10 */ f32 position[4];
    /* 0x20 */ u8 data[32];
} Particle;

#define PARTICLE_GONE 0x80 /* a bit of Particle.shape: it has been freed (assumed) */
#define PARTICLE_RGB 0xFFFFFF /* Particle.color without its alpha */
#define PARTICLE_SIZE_ONE 210000.0f /* Particle.size for a size of 1 (rac1-decomp's meaning, assumed) */

/* Particle.blend: a value for the GS register ALPHA (documented, GS User's Manual). */
#define PARTICLE_BLENDS 0x44 /* mixes with what is behind it, by its alpha */
#define PARTICLE_ADDS 0x48 /* makes what is behind it brighter */

/*
 * Particle.draw_range. Low half: how near to the camera it is drawn, in quarter units. High half:
 * how far away, in steps of 32 units (rac1-decomp's meaning, assumed). near is a float.
 */
#define PARTICLE_DRAW_RANGE(near, far) (FloatToInt((near) * 4.0f) + ((far) << 4))

/* Particle.type. Each is named after its update function (part_init_update_table). */
enum ParticleType {
    PARTICLE_FALLING = 0,
    PARTICLE_FADING_TEXTURE = 1,
    PARTICLE_FADING_EFFECT = 2,
    PARTICLE_NOOP_A = 3,
    PARTICLE_SCALING = 4,
    PARTICLE_RISING_FADE = 5,
    PARTICLE_COLLIDING_EFFECT = 6,
    PARTICLE_GROWING_FADE = 7,
    PARTICLE_COLOR_BLEND = 8,
    PARTICLE_FADE_IN_OUT = 9,
    PARTICLE_SPARKLE = 10,
    PARTICLE_FIREWORK = 11,
    PARTICLE_DRIFTING = 12,
    PARTICLE_FLASH = 13,
    PARTICLE_ANCHORED_FADE = 14,
    PARTICLE_SPARK = 15,
    PARTICLE_FALLING_DROP = 16,
    PARTICLE_NOOP_B = 17,
    PARTICLE_PULSING = 18,
    PARTICLE_STREAK = 19,
    PARTICLE_BOUNCING_FADE = 20,
    PARTICLE_TRAILING_SPARK = 21,
    PARTICLE_VECTOR = 22,
    PARTICLE_FADING_PUFF = 23,
    PARTICLE_SOURCE_FOLLOWING = 24,
    PARTICLE_COLLIDING = 25,
    PARTICLE_TARGET_FOLLOWING = 26,
    PARTICLE_COLOR_RAMP = 27,
    PARTICLE_GLOW_PULSE = 28,
    PARTICLE_JOINT_GLOW = 29,
    PARTICLE_LINKED_EFFECT = 30,
    PARTICLE_TETHERED = 31,
    PARTICLE_FOLLOWING_GLOW = 32,
    PARTICLE_EXPIRING = 33,
    PARTICLE_SMOKE_WISP = 34,
    PARTICLE_FALLING_SPARK = 35,
    PARTICLE_ORBITING_GLOW = 36,
    PARTICLE_SMOOTHED_DRIFT = 37,
    PARTICLE_FADING_DRIFT = 38,
    PARTICLE_SOURCE_SHIMMER = 39,
    PARTICLE_SPLITTING_SPARK = 40,
    PARTICLE_TIMER_UNLESS_PERMANENT = 41,
    PARTICLE_FADING_SPLIT_SPARK = 42,
    PARTICLE_SMOKE = 43,
    PARTICLE_COLOR_PACKED = 44,
    PARTICLE_BOUNDED_FADE = 45,
    PARTICLE_SPINNING_SPARK = 46,
    PARTICLE_SLOWING_FADE = 47,
    PARTICLE_COLOR_TWEEN = 48,
    PARTICLE_STREAK_COLLISION = 49,
    PARTICLE_SPINNING_FALL = 50,
    PARTICLE_DRIFTING_FADE = 51,
    PARTICLE_SIZE_TWEEN = 52,
    PARTICLE_SIZE_ALPHA_TWEEN = 53,
    PARTICLE_TRAIL_EMITTER = 54,
    PARTICLE_FOLLOWING_MOBY = 55,
    PARTICLE_GROWING_DIM = 56,
    PARTICLE_DRIFTING_SPARK = 57,
    PARTICLE_BURST_EFFECT = 58,
    PARTICLE_VIEW_ANCHORED = 59,
    PARTICLE_SIZE_FADE = 60,
    PARTICLE_JOINT_FOLLOWING_GLOW = 61,
    PARTICLE_STEP_FADE = 62,
    PARTICLE_TIMER = 63,
    PARTICLE_BOUNCING_SPLIT = 64,
    PARTICLE_COLLIDING_SPARK = 65,
    PARTICLE_GROWING_STEP_FADE = 66,
    PARTICLE_ATTACHED_SPARK_EMITTER = 67,
    PARTICLE_MOBY_JOINT_EFFECT = 68,
    PARTICLE_ATTACHED_ROTATING = 69,
    PARTICLE_STEP_FADE_TIMER = 70,
    PARTICLE_ATTRACTED = 71,
    PARTICLE_SPINNING_FRAME = 72,
    PARTICLE_FALLING_GROUND = 73,
    PARTICLE_OWNER_FOLLOWING_SPARK = 74,
    PARTICLE_DRAGGED_FALLING = 75,
    PARTICLE_COLOR_AND_TIMER = 76,
    PARTICLE_SCALED_COLOR = 77,
    PARTICLE_OWNER_ORBITING = 78,
    PARTICLE_ANCHORED_FADING = 79,
    PARTICLE_SHRINKING_FADE = 80,
    PARTICLE_BURST_EMBER = 81,
    PARTICLE_SPLIT_SPARK_LOW_GRAVITY = 82,
    PARTICLE_SPARK_EMITTING = 83,
    PARTICLE_PULSING_2 = 84,
    PARTICLE_DISPATCHED = 85,
    PARTICLE_KEYFRAMED = 86,
    PARTICLE_MOBY_FOLLOWING_EMITTER = 87,
    PARTICLE_SPIN_FALLING = 88,
    PARTICLE_MOBY_ATTACHED = 89,
    PARTICLE_SPARK_TRAIL = 90,
    PARTICLE_TRAIL = 91,
    PARTICLE_DELAYED_SIZE_ALPHA = 92,
    PARTICLE_DISPATCHED_93 = 93,
    PARTICLE_GROWING_FALLING = 94,
    PARTICLE_STRETCHED_STREAK = 95,
    PARTICLE_SLOWING_FADE_2 = 96,
    PARTICLE_FADING_DRIFT_ALT = 97,
    PARTICLE_SIZE_CHANGING = 98,
    PARTICLE_FLOATING_DUST = 99,
    PARTICLE_FALLING_DRIFT = 100,
    PARTICLE_ORBITING = 101,
    PARTICLE_FALLING_SMOKE = 102,
    PARTICLE_EXPIRING_2 = 103,
    PARTICLE_FADING_SPIN = 104,
    PARTICLE_FADING_FALLING = 105,
    PARTICLE_FLYING = 106,
    PARTICLE_DRIFT = 107,
    PARTICLE_COLOR_CHANGING = 108,
    PARTICLE_SWIRLING = 109,
    PARTICLE_GROWING_FADING = 110
};

/* Takes a free particle of a type (PARTICLE_*), or 0 when all are in use. */
extern Particle *part_alloc(int type);
/* Counts a frame off the timer; true when it has run out. */
extern int FastDecTimer(void *timer);
/* Frees the particle. */
extern void part_kill(void *particle);

#endif /* STRUCTS_PARTICLE_H */
