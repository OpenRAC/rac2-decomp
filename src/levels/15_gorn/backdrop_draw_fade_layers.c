#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "pvars/backdrop.h"
#include "structs/vector.h"
#include "structs/world_quad.h"
#include "game/render.h"

extern Moby *g_moby_pool_start_l15;
extern CameraSystem g_camera_l15;
extern int g_backdrop_fade_layers_enabled;
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern int FloatToInt(float);
/* Draws the backdrop's scrolling translucent layers on one quad, with alpha set by the tracked
   moby's height. Two layers are always drawn; two more only while that moby is below height 465
   and the fade layers are enabled. */
void backdrop_draw_fade_layers(Moby *moby)
{
    WorldQuad layer_v, layer_u, low_layer_v, low_layer_u;
    Vec4 center, up, side, corner;
    BackdropVars *pvars = moby->pvars;
    Moby *tracked_moby = &g_moby_pool_start_l15[*(int *)pvars];
    int alpha, fade;
    unsigned int color;
    gfx_init_quad_packet_state(&layer_v, 0x48, 0, 0x80);
    qcopy(&center, g_camera_l15.matrix[0]);
    vec_scale_to_length(&center, &center, 0.5f);
    FastVecAdd(&center, g_camera_l15.pos, &center);
    qcopy(&up, g_camera_l15.matrix[1]);
    vec_scale_to_length(&up, &up, 0.35f);
    qcopy(&side, g_camera_l15.matrix[2]);
    vec_scale_to_length(&side, &side, 0.35f);
    FastVecSub(&corner, &center, &up);
    FastVecAdd(&corner, &corner, &side);
    qcopy(layer_v.corners[0], &corner);
    qcopy(layer_u.corners[0], &corner);
    qcopy(low_layer_v.corners[0], &corner);
    qcopy(low_layer_u.corners[0], &corner);
    FastVecSub(&corner, &center, &up);
    FastVecSub(&corner, &corner, &side);
    qcopy(layer_v.corners[1], &corner);
    qcopy(layer_u.corners[1], &corner);
    qcopy(low_layer_v.corners[1], &corner);
    qcopy(low_layer_u.corners[1], &corner);
    FastVecAdd(&corner, &center, &up);
    FastVecAdd(&corner, &corner, &side);
    qcopy(layer_v.corners[2], &corner);
    qcopy(layer_u.corners[2], &corner);
    qcopy(low_layer_v.corners[2], &corner);
    qcopy(low_layer_u.corners[2], &corner);
    FastVecAdd(&corner, &center, &up);
    FastVecSub(&corner, &corner, &side);
    qcopy(layer_v.corners[3], &corner);
    qcopy(layer_u.corners[3], &corner);
    qcopy(low_layer_v.corners[3], &corner);
    qcopy(low_layer_u.corners[3], &corner);
    /* Each layer keeps its own texture scroll offset in pvars, wrapped by 8; the layers
       alternate between scrolling in V and in U. */
    pvars->scroll_v -= 0.00025f;
    if (pvars->scroll_v <= -8.0f) pvars->scroll_v += 8.0f;
    layer_v.uv[0][0] = 0; layer_v.uv[0][1] = pvars->scroll_v;
    layer_v.uv[1][0] = 0; layer_v.uv[1][1] = pvars->scroll_v + 1;
    layer_v.uv[2][0] = 1; layer_v.uv[2][1] = pvars->scroll_v;
    layer_v.uv[3][0] = 1; layer_v.uv[3][1] = pvars->scroll_v + 1;
    alpha = FloatToInt(650.0f - tracked_moby->position[2]);
    if (alpha > 90) alpha = 90;
    layer_v.colors[0] = layer_v.colors[1] = layer_v.colors[2] = layer_v.colors[3] = ((unsigned int)(128 - alpha) << 24) | 0x808080;
    draw_world_quad(&layer_v, 0, 0);
    gfx_init_quad_packet_state(&layer_u, 0x48, 0, 0x80);
    pvars->scroll_u -= 0.0015f;
    if (pvars->scroll_u <= -8.0f) pvars->scroll_u += 8.0f;
    layer_u.uv[0][0] = pvars->scroll_u; layer_u.uv[0][1] = 0;
    layer_u.uv[1][0] = pvars->scroll_u; layer_u.uv[1][1] = 1;
    layer_u.uv[2][0] = pvars->scroll_u + 1; layer_u.uv[2][1] = 0;
    layer_u.uv[3][0] = pvars->scroll_u + 1; layer_u.uv[3][1] = 1;
    color = ((unsigned int)(90 - alpha) << 24) | 0x808080;
    layer_u.colors[0] = layer_u.colors[1] = layer_u.colors[2] = layer_u.colors[3] = color;
    draw_world_quad(&layer_u, 0, 0);
    if (tracked_moby->position[2] < 465.0f && g_backdrop_fade_layers_enabled) {
    gfx_init_quad_packet_state(&low_layer_v, 0x48, 0, 0x80);
    pvars->low_scroll_v -= 0.0025f;
    if (pvars->low_scroll_v <= -8.0f) pvars->low_scroll_v += 8.0f;
    low_layer_v.uv[0][0] = 0; low_layer_v.uv[0][1] = pvars->low_scroll_v;
    low_layer_v.uv[1][0] = 0; low_layer_v.uv[1][1] = pvars->low_scroll_v + 1;
    low_layer_v.uv[2][0] = 1; low_layer_v.uv[2][1] = pvars->low_scroll_v;
    low_layer_v.uv[3][0] = 1; low_layer_v.uv[3][1] = pvars->low_scroll_v + 1;
    fade = FloatToInt(tracked_moby->position[2] - 422.0f);
    if (fade > 42) fade = 42;
    alpha = 64 - fade * 3;
    if (alpha > 128) alpha = 128; else if (alpha < 0) alpha = 0;
    color = ((unsigned int)alpha << 24) | 0x808080;
    low_layer_v.colors[0] = low_layer_v.colors[1] = low_layer_v.colors[2] = low_layer_v.colors[3] = color;
    draw_world_quad(&low_layer_v, 0, 0);
    gfx_init_quad_packet_state(&low_layer_u, 0x48, 0, 0x80);
    pvars->low_scroll_u -= 0.0035f;
    if (pvars->low_scroll_u <= -8.0f) pvars->low_scroll_u += 8.0f;
    low_layer_u.uv[0][0] = pvars->low_scroll_u; low_layer_u.uv[0][1] = 0;
    low_layer_u.uv[1][0] = pvars->low_scroll_u; low_layer_u.uv[1][1] = 1;
    low_layer_u.uv[2][0] = pvars->low_scroll_u + 1; low_layer_u.uv[2][1] = 0;
    low_layer_u.uv[3][0] = pvars->low_scroll_u + 1; low_layer_u.uv[3][1] = 1;
    alpha -= 40;
    if (alpha < 0) alpha = 0;
    color = ((unsigned int)alpha << 24) | 0x808080;
    low_layer_u.colors[0] = low_layer_u.colors[1] = low_layer_u.colors[2] = low_layer_u.colors[3] = color;
    draw_world_quad(&low_layer_u, 0, 0);
    }
}
