#ifndef STRUCTS_PARTICLES_PART_UPDATE_OWNED_EFFECT_H
#define STRUCTS_PARTICLES_PART_UPDATE_OWNED_EFFECT_H

#include "common.h"
#include "structs/moby.h"

/* What makes the glows and counts them. */
typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ Moby *moby;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ s32 glow_count; /* of all kinds */
    /* 0x3C */ u8 unk_3C[4];
    /* 0x40 */ s32 drifting_count;
    /* 0x44 */ s32 staying_count;
} GlowOwner;

/* One glow. Each value goes from its start to its end over the phase that the glow is in. */
typedef struct {
    /* 0x00 */ f32 position[4];
    /* 0x10 */ f32 direction[4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 speed;
    /* 0x28 */ f32 spin_start; /* radians per frame */
    /* 0x2C */ f32 spin;
    /* 0x30 */ f32 spin_end;
    /* 0x34 */ f32 angle;
    /* 0x38 */ f32 camera_speed_start; /* along the view */
    /* 0x3C */ f32 camera_speed;
    /* 0x40 */ f32 camera_speed_end;
    /* 0x44 */ f32 size_start;
    /* 0x48 */ f32 size;
    /* 0x4C */ f32 size_end;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 timer;
    /* 0x58 */ s32 duration; /* what the timer started with */
    /* 0x5C */ s32 alpha_start;
    /* 0x60 */ s32 alpha;
    /* 0x64 */ s32 color_start;
    /* 0x68 */ s32 color;
    /* 0x6C */ s32 color_end;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 phase; /* enum GlowPhase */
    /* 0x78 */ s32 kind; /* enum GlowKind */
    /* 0x7C */ GlowOwner *owner; /* 0: the record is free */
} OwnedGlow;

#endif
