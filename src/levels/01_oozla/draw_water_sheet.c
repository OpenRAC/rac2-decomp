#include "common.h"
#include "globals/view_params.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/text.h"
#include "game/particles.h"
#include "game/gameplay.h"
#include "structs/camera.h"
#include "globals/render_scales.h"
#include "structs/world_quad.h"

/*
 * Counterpart of RAC1's draw_pokitaru_ocean (homing_missile_and_water_sheet.c): a fading edge
 * strip, a far quad, and two scrolling layers of grid cells around the camera. As in RAC1, the
 * scroll table is declared in .sdata, so its address is one `la` macro instruction rather than a
 * split %hi/%lo pair; that makes the loop optimizer hoist both per-layer scroll pointers. This
 * unit needs -g for the measured division padding (docs/build/compiler-notes.md).
 */

typedef struct {
    int color0, color1, color2, color3, color4;
    float threshold, spacing;
    int texture;
    u32 unused;
    float altitude, depth;
} GridSettings;
extern int g_underwater_tint_default_l01 __attribute__((section(".sdata")));
extern ViewParams g_view_params_l01;
extern float g_camera_basis_vectors_l01[16], g_camera_eye_l01[4];
extern CameraSystem g_camera_l01;
extern float g_water_l01_height __attribute__((sda));
extern float g_wave_layer_uv_scales[2] __attribute__((sda));

extern TexCoord g_water_uv_offsets[] __attribute__((section(".sdata")));
extern Vec3f g_water_glint_positions_a[], g_water_glint_positions_b[];
extern u32 g_water_glint_colors_a[], g_water_glint_colors_b[];
extern TexCoord g_water_glint_uvs_a[], g_water_glint_uvs_b[];
/* Draws the ocean: a fading strip at the shore, a far-away sheet of water, and two moving layers of water tiles around the camera. */
void DrawWaterSheet(Moby *object)
{
    Vec4 point, scratch, right, up;
    Vec4 corners[4], along_left, along_right;
    WorldQuad packet;
    GridSettings *settings = object->pvars;
    float saved1, saved0;
    float x, y, t, factor;
    float grid_start;
    int i, layer, count, start;
    int color, lower_color, upper_color;
    saved0 = g_view_params_l01.fog_near_value;
    saved1 = g_view_params_l01.fog_far_value;
    if (g_hero.state.current != HERO_STATE_VISIBOMB && g_underwater_tint_default_l01 == 0) {
        g_view_params_l01.fog_near_value = 255.0f;
        g_view_params_l01.fog_far_value = 249.9f;
    }
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX | GS_BLEND_FIXED(50));
    VU1_addGSregister(GS_REG_CLAMP, GS_CLAMP_REPEAT);
    VU1_addGSregister(GS_REG_TEX1, GS_TEX1_SMOOTH);
    VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(63) | GS_FAIL_COLOUR_AND_ALPHA | GS_DEPTH_CLOSER);
    VU1_addGSregister(GS_REG_TEX0, GetEffectTextureDescriptor(0x16));
    font_queue_vu_state();
    right.f[0] = 1.0f; right.f[1] = 0.0f;
    right.f[2] = 0.0f; right.f[3] = 1.0f;
    matrix_mul_vec3(&right, &right, g_camera_l01.matrix[0]);
    up.f[0] = 0.0f; up.f[1] = 1.0f;
    up.f[2] = 0.0f; up.f[3] = 1.0f;
    matrix_mul_vec3(&up, &up, g_camera_l01.matrix[0]);
    right.f[2] = 0.0f;
    vec_scale_to_length(&right, &right, 1.0f);
    up.f[2] = 0.0f;
    vec_scale_to_length(&up, &up, 1.0f);
    vec_scale_to_length(&point, &right, -75.0f);
    vec_scale_to_length(&scratch, &up, -87.0f);
    FastVecAdd(corners, &point, &scratch);
    vec_scale_to_length(&scratch, &up, 87.0f);
    FastVecAdd(&corners[2], &point, &scratch);
    vec_scale_to_length(&point, &right, settings->depth);
    vec_scale_to_length(&scratch, &up, -750.0f);
    FastVecAdd(&corners[1], &point, &scratch);
    vec_scale_to_length(&scratch, &up, 750.0f);
    FastVecAdd(&corners[3], &point, &scratch);
    for (i = 0; i < 4; ++i) {
        FastVecAdd(&corners[i], &corners[i], g_camera_l01.pos);
        corners[i].f[2] = g_water_l01_height;
    }
    FastVecSub(&along_left, &corners[1], corners);
    FastVecSub(&along_right, &corners[3], &corners[2]);
    t = 10.0f;
    for (i = 0; i < 12; i += 2) {
        factor = IntToFloat(i) * 0.1f;
        color = FastTweenColor(settings->color0, settings->color1, IntToFloat(i) / t);
        FastVecScale(&point, &along_left, factor);
        g_water_glint_colors_a[i] = color;
        g_water_glint_uvs_a[i].u = 0.0f;
        g_water_glint_uvs_a[i].v = 0.0f;
        FastVecAdd(&point, &point, corners);
        g_water_glint_positions_a[i].x = point.f[0];
        g_water_glint_positions_a[i].y = point.f[1];
        g_water_glint_positions_a[i].z = point.f[2];
        FastVecScale(&point, &along_right, factor);
        g_water_glint_colors_a[i+1] = color;
        g_water_glint_uvs_a[i+1].u = 0.0f;
        g_water_glint_uvs_a[i+1].v = 0.0f;
        FastVecAdd(&point, &point, &corners[2]);
        g_water_glint_positions_a[i+1].x = point.f[0];
        g_water_glint_positions_a[i+1].y = point.f[1];
        g_water_glint_positions_a[i+1].z = point.f[2];
    }
    part_draw_glint_effect(12, g_water_glint_positions_a, g_water_glint_colors_a, g_water_glint_uvs_a, 1);
    packet.tex0 = GetEffectTextureDescriptor(0x16);
    packet.tex1 = GS_TEX1_SMOOTH;
    packet.alpha = GS_BLEND_MIX | GS_BLEND_FIXED(128);
    packet.clamp = GS_CLAMP_REPEAT;
    if (settings->threshold < g_camera_l01.pos[2] - settings->altitude &&
        g_hero.state.current != HERO_STATE_VISIBOMB && g_underwater_tint_default_l01 == 0) {
        packet.uv[0][0] = 0;
        packet.uv[0][1] = 0;
        packet.uv[1][0] = 0;
        packet.uv[1][1] = 0;
        packet.uv[2][0] = 0;
        packet.uv[2][1] = 0;
        packet.uv[3][0] = 0;
        packet.uv[3][1] = 0;
        packet.colors[0] = settings->color1;
        packet.colors[1] = settings->color2;
        packet.colors[2] = packet.colors[0];
        packet.colors[3] = packet.colors[1];
        *(VecQuad *)packet.corners[0] = corners[1].q;
        *(VecQuad *)packet.corners[1] = corners[1].q;
        packet.corners[1][2] = g_camera_l01.pos[2] - settings->altitude;
        *(VecQuad *)packet.corners[2] = corners[3].q;
        *(VecQuad *)packet.corners[3] = corners[3].q;
        packet.corners[3][2] = g_camera_l01.pos[2] - settings->altitude;
        draw_world_quad(&packet, 0, 0);
    }
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_ADD | GS_BLEND_FIXED(128));
    VU1_addGSregister(GS_REG_CLAMP, GS_CLAMP_REPEAT);
    grid_start = -2.0f;
    VU1_addGSregister(GS_REG_TEX1, GS_TEX1_SMOOTH);
    VU1_addGSregister(GS_REG_TEST, 0x513F0);
    lower_color = settings->color3;
    upper_color = settings->color4;
    t = 1.0f;
    lower_color = FastTweenColor(0, lower_color, t);
    upper_color = FastTweenColor(0, upper_color, t);
    for (layer = 0; layer < 2; ++layer) {
        int texture_id = layer + 0x3F;
        VU1_addGSregister(GS_REG_TEX0, GetEffectTextureDescriptor(settings->texture + texture_id));
        for (y = settings->spacing * grid_start; y < settings->spacing * 2.0f;
             y += settings->spacing) {
            count = 0;
            for (x = settings->spacing * grid_start; x < settings->spacing * 2.0f;
                 x += settings->spacing) {
                start = count;
                g_water_glint_uvs_b[count].u = x / (settings->spacing * 2.0f) * g_wave_layer_uv_scales[layer] + g_water_uv_offsets[layer].u;
                g_water_glint_uvs_b[count].v = y / (settings->spacing * 2.0f) * g_wave_layer_uv_scales[layer] + g_water_uv_offsets[layer].v;
                g_water_glint_positions_b[count].x = x + g_camera_l01.pos[0] + 1.0f;
                g_water_glint_positions_b[count].y = y + g_camera_l01.pos[1] + 1.0f;
                g_water_glint_positions_b[count].z = g_water_l01_height;
                i = count + 1;
                g_water_glint_uvs_b[i].u = x / (settings->spacing * 2.0f) * g_wave_layer_uv_scales[layer] + g_water_uv_offsets[layer].u;
                g_water_glint_uvs_b[i].v = (y + settings->spacing) / (settings->spacing * 2.0f) * g_wave_layer_uv_scales[layer] + g_water_uv_offsets[layer].v;
                g_water_glint_positions_b[i].x = x + g_camera_l01.pos[0] + 1.0f;
                g_water_glint_positions_b[i].y = y + settings->spacing + g_camera_l01.pos[1] + 1.0f;
                g_water_glint_positions_b[i].z = g_water_l01_height;
                i = count + 2;
                g_water_glint_uvs_b[i].u = (x + settings->spacing) / (settings->spacing * 2.0f) * g_wave_layer_uv_scales[layer] + g_water_uv_offsets[layer].u;
                g_water_glint_uvs_b[i].v = y / (settings->spacing * 2.0f) * g_wave_layer_uv_scales[layer] + g_water_uv_offsets[layer].v;
                g_water_glint_positions_b[i].x = x + settings->spacing + g_camera_l01.pos[0] + 1.0f;
                g_water_glint_positions_b[i].y = y + g_camera_l01.pos[1] + 1.0f;
                g_water_glint_positions_b[i].z = g_water_l01_height;
                i = count + 3;
                g_water_glint_uvs_b[i].u = (x + settings->spacing) / (settings->spacing * 2.0f) * g_wave_layer_uv_scales[layer] + g_water_uv_offsets[layer].u;
                g_water_glint_uvs_b[i].v = (y + settings->spacing) / (settings->spacing * 2.0f) * g_wave_layer_uv_scales[layer] + g_water_uv_offsets[layer].v;
                g_water_glint_positions_b[i].x = x + settings->spacing + g_camera_l01.pos[0] + 1.0f;
                g_water_glint_positions_b[i].y = y + settings->spacing + g_camera_l01.pos[1] + 1.0f;
                g_water_glint_positions_b[i].z = g_water_l01_height;
                for (i = start; i < start + 4; ++i) {
                    point.f[0] = g_water_glint_positions_b[i].x - g_camera_l01.pos[0];
                    point.f[1] = g_water_glint_positions_b[i].y - g_camera_l01.pos[1];
                    point.f[2] = g_water_glint_positions_b[i].z - g_camera_l01.pos[2];
                    point.f[3] = 1.0f;
                    t = vec_length_xy(&point) / (settings->spacing * 2.0f);
                    if (t > 1.0f) t = 1.0f;
                    g_water_glint_colors_b[i] = FastTweenColor(lower_color, upper_color, t);
                }
                count += 4;
                if (count >= 64) raise_kernel_trap();
            }
            part_draw_glint_effect(count, g_water_glint_positions_b, g_water_glint_colors_b, g_water_glint_uvs_b, 1);
        }
    }
    g_view_params_l01.fog_near_value = saved0; g_view_params_l01.fog_far_value = saved1;
    VU1_addGSregister(GS_REG_TEST, 0x5360A);
}
