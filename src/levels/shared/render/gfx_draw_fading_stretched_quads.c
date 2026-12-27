#include "common.h"
#include "structs/camera.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/world_quad.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GfxDraw9Vars {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 pad_24[0x8];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 pad_30[0x10];
    /* 0x40 */ u32 color;
    /* 0x44 */ u8 pad_44[0x4];
    /* 0x48 */ s32 font_id;
} GfxDraw9Vars;

extern Vec4 g_zero_vector_l00 MACRO_ADDR;
extern CameraSystem g_camera_l00;

/* Debug line labels reproduce the measured assembler division padding. */
/* Draws a stretched square many times along a line, with each copy fainter than the one before. */
void gfx_draw_fading_stretched_quads(Moby *moby)
{
    WorldQuad packet;
    Vec4 travel_step, corner_step0, corner_step1, corner_step2, corner_step3, center, scaled;
    GfxDraw9Vars *vars = moby->pvars;
    int count = vars->unk_20;
    int i = 0;
    float scale_step, divisor;
    packet.colors[3] = 0x08404040;
    packet.colors[2] = 0x08404040;
    packet.colors[1] = 0x08404040;
    packet.colors[0] = 0x08404040;
    *(int *)packet.uv[0] = 0;
    packet.uv[0][1] = 0;
    *(int *)packet.uv[1] = 0;
    packet.uv[1][1] = 1.0f;
    packet.uv[2][0] = 1.0f;
    packet.uv[2][1] = 0;
    packet.uv[3][0] = 1.0f;
    packet.uv[3][1] = 1.0f;
    gfx_init_quad_packet_state(&packet, vars->font_id, 1, 0x80);
    packet.clamp = GS_CLAMP_REPEAT;
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_ADD | GS_BLEND_FIXED(128));
    VU1_addGSregister(GS_REG_CLAMP, GS_CLAMP_REPEAT);
    VU1_addGSregister(GS_REG_TEX1, GS_TEX1_SMOOTH);
    VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(63) | GS_FAIL_COLOUR_AND_ALPHA | GS_DEPTH_CLOSER);
    FastVecSub(&corner_step0, &g_zero_vector_l00, g_camera_l00.matrix[1]);
    FastVecSub(&corner_step0, &corner_step0, g_camera_l00.matrix[2]);
    FastVecSub(&corner_step1, g_camera_l00.matrix[2], g_camera_l00.matrix[1]);
    FastVecSub(&corner_step2, g_camera_l00.matrix[1], g_camera_l00.matrix[2]);
    FastVecAdd(&corner_step3, g_camera_l00.matrix[1], g_camera_l00.matrix[2]);
    FastVecSub(&center, g_camera_l00.pos, vars);
    vec_scale_to_length(&center, &center, 0.75f);
    FastVecAdd(&center, vars, &center);
    FastVecScale(&scaled, &corner_step0, vars->unk_0C);
    FastVecAdd(packet.corners, &scaled, &center);
    FastVecScale(&scaled, &corner_step1, vars->unk_0C);
    FastVecAdd(packet.corners[1], &scaled, &center);
    FastVecScale(&scaled, &corner_step2, vars->unk_0C);
    FastVecAdd(packet.corners[2], &scaled, &center);
    FastVecScale(&scaled, &corner_step3, vars->unk_0C);
    FastVecAdd(packet.corners[3], &scaled, &center);
    divisor = count - 1;
    scale_step = (vars->unk_10[3] - vars->unk_0C) / divisor;
    FastVecSub(&travel_step, vars->unk_10, vars);
    FastVecScale(&travel_step, &travel_step, 1.0f / divisor);
    FastVecScale(&scaled, &corner_step0, scale_step);
    FastVecAdd(&corner_step0, &scaled, &travel_step);
    FastVecScale(&scaled, &corner_step1, scale_step);
    FastVecAdd(&corner_step1, &scaled, &travel_step);
    FastVecScale(&scaled, &corner_step2, scale_step);
    FastVecAdd(&corner_step2, &scaled, &travel_step);
    FastVecScale(&scaled, &corner_step3, scale_step);
    FastVecAdd(&corner_step3, &scaled, &travel_step);
    for (; i < count; i++) {
        int alpha;
        unsigned int color;
        FastVecAdd(packet.corners, packet.corners, &corner_step0);
        FastVecAdd(packet.corners[1], packet.corners[1], &corner_step1);
        FastVecAdd(packet.corners[2], packet.corners[2], &corner_step2);
        FastVecAdd(packet.corners[3], packet.corners[3], &corner_step3);
        alpha = FloatToInt((float)vars->unk_2C * (float)(count - i) / (float)count);
        if (alpha > 255) alpha = 255;
        else if (alpha < 0) alpha = 0;
        color = vars->color + (alpha << 24);
        packet.colors[3] = color;
        packet.colors[2] = color;
        packet.colors[1] = color;
        packet.colors[0] = color;
        if (alpha > 0) draw_world_quad((char *)&packet, 0, 0);
    }
}
