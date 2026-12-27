#ifndef GLOBALS_VIEW_PARAMS_H
#define GLOBALS_VIEW_PARAMS_H
#include "common.h"
#include "structs/vector.h"

/* What the camera sees: the angles of view, the matrices, the size of the screen and the fog (g_view_params). */
typedef struct ViewParams {
    /* 0x000 */ s32 fog_color; /* this and the next three are one GIF tag */
    /* 0x004 */ s32 tag_prim;
    /* 0x008 */ s32 tag_registers;
    /* 0x00C */ s32 tag_registers_high;
    /* 0x010 */ Vec4 regs[5];
    /* 0x060 */ Vec4 gif[4];
    /* 0x0A0 */ f32 near_clip;
    /* 0x0A4 */ f32 far_clip;
    /* 0x0A8 */ f32 aspect_x;
    /* 0x0AC */ f32 aspect_y;
    /* 0x0B0 */ f32 fov; /* across; this and the next are the tangents of half the angle */
    /* 0x0B4 */ f32 fov_y;
    /* 0x0B8 */ f32 fov_inverse_cos;
    /* 0x0BC */ f32 fov_y_inverse_cos;
    /* 0x0C0 */ f32 proj[16];
    /* 0x100 */ f32 proj2[16];
    /* 0x140 */ f32 proj3[16];
    /* 0x180 */ Vec4 inverse_screen_scale;
    /* 0x190 */ Vec4 screen_scale;
    /* 0x1A0 */ Vec4 screen_bias;
    /* 0x1B0 */ Vec4 inverse_projection_scale;
    /* 0x1C0 */ Vec4 viewport_aspect;
    /* 0x1D0 */ Vec4 aspect_scale;
    /* 0x1E0 */ Vec4 clip_scale;
    /* 0x1F0 */ Vec4 clip_distances;
    /* 0x200 */ f32 half_width;
    /* 0x204 */ f32 half_height;
    /* 0x208 */ f32 center_x4;
    /* 0x20C */ f32 center_y4;
    /* 0x210 */ f32 fog_mul;
    /* 0x214 */ f32 fog_add;
    /* 0x218 */ f32 fog_near;
    /* 0x21C */ f32 fog_far;
    /* 0x220 */ f32 fog_slope;
    /* 0x224 */ f32 fog_base;
    /* 0x228 */ f32 fog_near_value;
    /* 0x22C */ f32 fog_far_value;
    /* 0x230 */ s32 fog_r;
    /* 0x234 */ s32 fog_g;
    /* 0x238 */ s32 fog_b;
    /* 0x23C */ s32 background_r;
    /* 0x240 */ s32 background_g;
    /* 0x244 */ s32 background_b;
} ViewParams;

#endif
