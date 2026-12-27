#include "common.h"
#include "structs/camera.h"
#include "enums/level.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/collision.h"
#include "globals/screen_adjust_offsets.h"
#include "structs/world_quad.h"

typedef struct {
    short current, end, active, unused06;
    float first, second, opacity;
    int unused14, effect, flash, unused20, unused24, unused28, unused2C, unused30, unused34, visible;
} GfxCountdownFlashContext;
extern ScreenAdjustOffsets g_screen_adjust_offsets;
extern int g_current_map_index __attribute__((sda));
extern CameraSystem g_camera_l00;
extern void gfx_draw_jittered_billboard_quad_copy(void *, float, float, float, float, float, int, int);

/* Interpolates linearly from a to b by the fraction t. */
static inline float lerp(float from, float to, float t)
{
    return from + (to - from) * t;
}

/* Draws a countdown flash effect: a white screen flash near the end, a camera shake, and a glowing sprite that fades in front of the camera. */
void gfx_draw_countdown_flash(Moby *object)
{
    WorldQuad packet;
    Vec4f up, difference, unit, center, horizontal, vertical, corner;
    GfxCountdownFlashContext *context = object->pvars;
    float amount, opacity, width;
    int delta;
    unsigned int color;

    if (context->end - context->current < 2 && context->active != 0 && context->flash != 0) {
        VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_ADD);
        gfx_draw_colored_rectangle(0, g_screen_adjust_offsets.height, 0, g_screen_adjust_offsets.width, 0xFFFFFFFF80808080UL);
    }
    if (context->effect != 0) {
        delta = context->end - context->current;
        if (delta < 10) {
            amount = lerp(context->first, context->second, (float)delta * 0.1f);
            gfx_draw_jittered_billboard_quad_copy(object->position, amount, 0.5f, 0.0f, 0.0f, 0.0f, 60, 0);
        } else if ((unsigned short)(context->current - 46) < 4) {
            amount = lerp(context->first, context->second, (float)(context->current - 45) * 0.1f);
            gfx_draw_jittered_billboard_quad_copy(object->position, amount, 0.5f, 0.0f, 0.0f, 0.0f, 60, 0);
        }
    }
    if (context->active != 0 && g_current_map_index != LEVEL_BOLDAN && g_current_map_index != LEVEL_SNIVELAK && context->visible != 0) {
        width = 0.075f;
        gravity_get_up_direction(object->position, (char *)&up, 1);
        opacity = IntToFloat(context->active);
        opacity *= context->opacity;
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
        FastVecSub(&difference, object->position, g_camera_l00.pos);
        vec_scale_to_length(&unit, &difference, 0.1f);
        FastVecAdd(&center, g_camera_l00.pos, &unit);
        FastVecCross(&horizontal, &difference, &up);
        vec_scale_to_length(&horizontal, &horizontal, width);
        FastVecCross(&vertical, &horizontal, &difference);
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
