#include "common.h"
#include "structs/camera.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/collision.h"
#include "globals/screen_adjust_offsets.h"
#include "structs/world_quad.h"

typedef struct {
    short frame, end_frame, active, unused06;
    float first, second, opacity;
    int unused14, effect, flash, unused20, unused24, unused28, unused2C, unused30, unused34, visible;
} ScreenFlashGlowContext;
extern ScreenAdjustOffsets g_screen_adjust_offsets;
extern CameraSystem g_camera_l00;
extern void gfx_draw_jittered_billboard_quad_copy_any(void *, float, float, float, float, float, int, int);

static inline float lerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

/* Flashes the screen white near the end of the effect, draws a glow, and shows a small sprite that fades with a timer. */
void screen_flash_and_glow_draw(Moby *moby)
{
    WorldQuad packet;
    Vec4f up, to_moby, near_offset, center, horizontal, vertical, corner;
    ScreenFlashGlowContext *vars = moby->pvars;
    float amount, opacity, width;
    int frames_left;
    unsigned int color;

    if (vars->end_frame - vars->frame < 2 && vars->active != 0 && vars->flash != 0) {
        VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_ADD);
        gfx_draw_colored_rectangle(0, g_screen_adjust_offsets.height, 0, g_screen_adjust_offsets.width, 0xFFFFFFFF80808080UL);
    }
    if (vars->effect != 0) {
        frames_left = vars->end_frame - vars->frame;
        if (frames_left < 10) {
            amount = lerp(vars->first, vars->second, (float)frames_left * 0.1f);
            gfx_draw_jittered_billboard_quad_copy_any(moby->position, amount, 0.5f, 0.0f, 0.0f, 0.0f, 60, 0);
        } else if ((unsigned short)(vars->frame - 46) < 4) {
            amount = lerp(vars->first, vars->second, (float)(vars->frame - 45) * 0.1f);
            gfx_draw_jittered_billboard_quad_copy_any(moby->position, amount, 0.5f, 0.0f, 0.0f, 0.0f, 60, 0);
        }
    }
    if (vars->active != 0) {
        width = 0.075f;
        gravity_get_up_direction(moby->position, (char *)&up, 1);
        opacity = IntToFloat(vars->active);
        opacity *= vars->opacity;
        gfx_init_quad_packet_state(&packet, 11, 4, 0x80);
        color = ((unsigned int)FloatToInt(opacity * 255.0f) << 24) | 0xFFFFFF;
        packet.colors[3] = color;
        packet.colors[2] = color;
        packet.colors[1] = color;
        packet.colors[0] = color;
        packet.uv[0][0] = 0.0f;
        packet.uv[0][1] = 0.0f;
        packet.uv[1][0] = 0.0f;
        packet.uv[1][1] = 1.0f;
        packet.uv[2][0] = 1.0f;
        packet.uv[2][1] = 0.0f;
        packet.uv[3][0] = 1.0f;
        packet.uv[3][1] = 1.0f;
        FastVecSub(&to_moby, moby->position, g_camera_l00.pos);
        vec_scale_to_length(&near_offset, &to_moby, 0.1f);
        FastVecAdd(&center, g_camera_l00.pos, &near_offset);
        FastVecCross(&horizontal, &to_moby, &up);
        vec_scale_to_length(&horizontal, &horizontal, width);
        FastVecCross(&vertical, &horizontal, &to_moby);
        vec_scale_to_length(&vertical, &vertical, width);
        FastVecAdd(&corner, &center, &vertical);
        FastVecAdd(packet.corners, &corner, &horizontal);
        FastVecSub(packet.corners[1], &corner, &horizontal);
        FastVecSub(&corner, &center, &vertical);
        FastVecAdd(packet.corners[2], &corner, &horizontal);
        FastVecSub(packet.corners[3], &corner, &horizontal);
        draw_world_quad(&packet, 0, 0);
    }
}
