#ifndef PVARS_RISE_FALL_MOBY_H
#define PVARS_RISE_FALL_MOBY_H

#include "common.h"

/*
 * Class 4959.
 * Its update: rise_fall_moby_update.
 */
typedef struct RiseFallMobyVars {
    /* 0x00 */ f32 acceleration;
    /* 0x04 */ f32 speed;
    /* 0x08 */ s32 speed_change;
    /* 0x0C */ s32 second_ticks;
    /* 0x10 */ s32 first_ticks;
    /* 0x14 */ f32 max_speed;
    /* 0x18 */ f32 distance;
    /* 0x1C */ s32 ticks;
    /* 0x20 */ s32 frames_left;
    /* 0x24 */ f32 wave_length;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 grid_scale;
    /* 0x34 */ f32 height_scale;
    /* 0x38 */ f32 wave_x;
    /* 0x3C */ f32 wave_y;
    /* 0x40 */ s32 surface;
    /* 0x44 */ s32 cuboid;
    /* 0x48 */ s32 texture_frame;
    /* 0x4C */ s32 surface_flags;
    /* 0x50 */ f32 left_x;
    /* 0x54 */ s32 first_left_x;
    /* 0x58 */ s32 first_right_x;
    /* 0x5C */ f32 right_x;
    /* 0x60 */ f32 left_y;
    /* 0x64 */ s32 first_left_y;
    /* 0x68 */ s32 first_right_y;
    /* 0x6C */ f32 right_y;
    /* 0x70 */ f32 base_z;
    /* 0x74 */ s32 start_alpha;
    /* 0x78 */ f32 sound_volume;
    /* 0x7C */ s32 end_alpha;
    /* 0x80 */ s32 life;
    /* 0x84 */ s32 start_ticks;
    /* 0x88 */ f32 end_size;
    /* 0x8C */ s32 timer;
    /* 0x90 */ s32 cell_x;
    /* 0x94 */ s32 cell_y;
    /* 0x98 */ s32 press_frames;
    /* 0x9C */ u8 pad_9C[0x4];
} RiseFallMobyVars;

typedef char RiseFallMobyVarsSizeCheck[(sizeof(RiseFallMobyVars) == 0xA0) ? 1 : -1];

#endif /* PVARS_RISE_FALL_MOBY_H */
