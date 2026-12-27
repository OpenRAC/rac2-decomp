#ifndef PVARS_PRISON_SPARK_H
#define PVARS_PRISON_SPARK_H

#include "common.h"

struct Moby;

/*
 * The pulse effect of the prison: a glow, two rings and sparks.
 * Its function: part_draw_spark_quads.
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
    /* 0x20 */ u8 pad_20[0x60];
    /* 0x80 */ f32 size;
    /* 0x84 */ u8 pad_84[0x10];
    /* 0x94 */ s32 spark_start_color;
    /* 0x98 */ s32 spark_end_color;
    /* 0x9C */ u8 pad_9C[0x4];
    /* 0xA0 */ f32 spark_end_scale;
    /* 0xA4 */ f32 spark_start_scale;
    /* 0xA8 */ s32 spark_frames;
    /* 0xAC */ f32 spark_peak;
    /* 0xB0 */ s32 spark_texture;
    /* 0xB4 */ f32 spark_distance;
    /* 0xB8 */ s32 core_texture;
    /* 0xBC */ f32 core_scale;
    /* 0xC0 */ s32 core_color;
} PrisonSparkVars;

#endif /* PVARS_PRISON_SPARK_H */
