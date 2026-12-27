#ifndef PVARS_PRISON_SPARK_H
#define PVARS_PRISON_SPARK_H

#include "common.h"

struct Moby;

/*
 * The pulse effect of the prison: a core, a glow that turns, two rings and sparks.
 * Its functions: UpdatePrisonPulseEffect, DrawAnimatedPrisonQuads, part_draw_spark_quads.
 */
typedef struct PrisonSparkVars {
    /* 0x00 */ f32 glow_angle;
    /* 0x04 */ s32 glow_texture;
    /* 0x08 */ f32 glow_scale;
    /* 0x0C */ s32 glow_color;
    /* 0x10 */ s32 ring_frames;
    /* 0x14 */ f32 ring_peak; /* the part of its time at which a ring is brightest */
    /* 0x18 */ f32 ring_scale;
    /* 0x1C */ s32 ring_texture;
    /* two of the four rings are drawn */
    /* 0x20 */ f32 ring_rate[4]; /* a ring takes ring_frames / this */
    /* 0x30 */ u32 ring_start_color[4];
    /* 0x40 */ u32 ring_end_color[4];
    /* 0x50 */ s32 ring_timer[4];
    /* 0x60 */ f32 ring_turns[4]; /* how far a ring turns in its time */
    /* 0x70 */ f32 unk_70[4];
    /* 0x80 */ f32 size;
    /* 0x84 */ f32 base_size;
    /* 0x88 */ f32 pulse_size; /* added to base_size, up and down */
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ s32 pulse_frames;
    /* 0x94 */ s32 spark_start_color;
    /* 0x98 */ s32 spark_end_color;
    /* 0x9C */ f32 unk_9C;
    /* 0xA0 */ f32 spark_end_scale;
    /* 0xA4 */ f32 spark_start_scale;
    /* 0xA8 */ s32 spark_frames;
    /* 0xAC */ f32 spark_peak;
    /* 0xB0 */ s32 spark_texture;
    /* 0xB4 */ f32 spark_distance;
    /* 0xB8 */ s32 core_texture;
    /* 0xBC */ f32 core_scale;
    /* 0xC0 */ s32 core_color;
    /* 0xC4 */ s32 sound; /* -1: none */
} PrisonSparkVars;

#endif /* PVARS_PRISON_SPARK_H */
