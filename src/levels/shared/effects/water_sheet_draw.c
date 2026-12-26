#include "common.h"
#include "enums/level.h"
#include "structs/gs_packet.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "game/particles.h"
#include "structs/camera.h"
/* water_sheet_draw: the water sheet draw callback of Dobbo and Yeedil.
 * Adapted from public OpenRAC/rac1-decomp draw_pokitaru_ocean
 * (src/overlays/shared/homing_missile_and_water_sheet.c, GPL-3.0): RAC2 drops
 * the far quad and the height fade, and lifts each grid layer 0.05 above the
 * water height. Own unit: -G8 for the gp-relative wave speeds, -g for the
 * nops before the strip's div.s. */
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/world_quad.h"
#include "structs/vector.h"

typedef struct {
    int strip_start_color;
    int strip_end_color;
    int f8;
    int grid_inner_color;
    int grid_outer_color;
    float f14;
    float tile_size;
    int texture_offset;
    int f20;
    float f24;
    float far_distance;
    float f2C;
    int pad30, pad34, f38;
} Data;
typedef struct { char pad[0x228]; float f228, f22C; } Fog;

extern int g_current_map_index MACRO_ADDR;
extern char g_fog_state[];
extern int g_water_sheet_disable MACRO_ADDR;
extern char g_camera_matrix[];
extern float g_camera_l09_position[];
extern float g_water_sheet_z MACRO_ADDR;
extern CameraSystem g_camera_l09_state;
extern Vec3f g_water_sheet_positions[];
extern int g_water_sheet_colors[];
extern TexCoord g_water_sheet_uvs[];
extern Vec3f g_water_sheet_fade_positions[];
extern int g_water_sheet_fade_colors[];
extern TexCoord g_water_sheet_fade_uvs[];
extern float g_water_sheet_uv_scales[2] __attribute__((sda));
extern TexCoord g_water_layer_uv_offsets[] MACRO_ADDR;

/* Draws the fading edge strip and two scrolling water grid layers. */
void water_sheet_draw(Moby *moby) {
    Vec4f offset;
    Vec4f side_offset;
    Vec4f forward_axis;
    Vec4f side_axis;
    Vec4f corners[4];
    Vec4f left_edge;
    Vec4f right_edge;
    WorldQuad quad;
    Data *vars = (Data *)moby->pvars;
    float saved_fog_228 = ((Fog *)g_fog_state)->f228;
    float saved_fog_22c = ((Fog *)g_fog_state)->f22C;
    int i;
    int layer;
    int inner_color;
    int outer_color;
    int vertex_count;
    float t;
    float x;
    float y;

    if (g_hero.state.current != HERO_STATE_VISIBOMB && g_water_sheet_disable == 0) {
        ((Fog *)g_fog_state)->f228 = 255.0f;
        ((Fog *)g_fog_state)->f22C = 249.9f;
    }
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX | GS_BLEND_FIXED(50));
    VU1_addGSregister(GS_REG_CLAMP, GS_CLAMP_REPEAT);
    VU1_addGSregister(GS_REG_TEX1, GS_TEX1_SMOOTH);
    if (vars->f38) VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(16) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    else VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(63) | GS_FAIL_COLOUR_AND_ALPHA | GS_DEPTH_CLOSER);
    VU1_addGSregister(GS_REG_TEX0, GetEffectTextureDescriptor(0x16));
    font_queue_vu_state();
    forward_axis.x = 1.0f;
    forward_axis.y = 0.0f;
    forward_axis.z = 0.0f;
    forward_axis.w = 1.0f;
    matrix_mul_vec3(&forward_axis, &forward_axis, g_camera_matrix);
    side_axis.x = 0.0f;
    side_axis.y = 1.0f;
    side_axis.z = 0.0f;
    side_axis.w = 1.0f;
    matrix_mul_vec3(&side_axis, &side_axis, g_camera_matrix);
    if (g_current_map_index != LEVEL_BOLDAN) forward_axis.z = 0.0f;
    vec_scale_to_length(&forward_axis, &forward_axis, 1.0f);
    if (g_current_map_index != LEVEL_BOLDAN) side_axis.z = 0.0f;
    vec_scale_to_length(&side_axis, &side_axis, 1.0f);
    vec_scale_to_length(&offset, &forward_axis, -75.0f);
    vec_scale_to_length(&side_offset, &side_axis, -87.0f);
    FastVecAdd(corners, &offset, &side_offset);
    vec_scale_to_length(&side_offset, &side_axis, 87.0f);
    FastVecAdd(&corners[2], &offset, &side_offset);
    vec_scale_to_length(&offset, &forward_axis, vars->far_distance);
    vec_scale_to_length(&side_offset, &side_axis, -750.0f);
    FastVecAdd(&corners[1], &offset, &side_offset);
    vec_scale_to_length(&side_offset, &side_axis, 750.0f);
    FastVecAdd(&corners[3], &offset, &side_offset);
    for (i = 0; i < 4; i++) {
        Vec4f *corner = &corners[i];
        FastVecAdd(corner, corner, g_camera_l09_position);
        corner->z = g_water_sheet_z;
    }
    FastVecSub(&left_edge, &corners[1], corners);
    FastVecSub(&right_edge, &corners[3], &corners[2]);
    t = 10.0f;
    /* Builds the edge strip: six vertex pairs stepping halfway from the near corners to the far
       ones while the color blends. */
    for (i = 0; i < 12; i += 2) {
        float f = IntToFloat(i) * 0.1f;
        float blend = IntToFloat(i);
        int col;
        blend = blend / t;
        col = FastTweenColor(vars->strip_start_color, vars->strip_end_color, blend);
        FastVecScale(&offset, &left_edge, f);
        g_water_sheet_colors[i] = col;
        g_water_sheet_uvs[i].u = 0.0f;
        g_water_sheet_uvs[i].v = 0.0f;
        FastVecAdd(&offset, &offset, corners);
        g_water_sheet_positions[i].x = offset.x;
        g_water_sheet_positions[i].y = offset.y;
        g_water_sheet_positions[i].z = offset.z;
        FastVecScale(&offset, &right_edge, f);
        g_water_sheet_colors[i + 1] = col;
        g_water_sheet_uvs[i + 1].u = 0.0f;
        g_water_sheet_uvs[i + 1].v = 0.0f;
        FastVecAdd(&offset, &offset, &corners[2]);
        g_water_sheet_positions[i + 1].x = offset.x;
        g_water_sheet_positions[i + 1].y = offset.y;
        g_water_sheet_positions[i + 1].z = offset.z;
    }
    part_draw_glint_effect(0xC, g_water_sheet_positions, g_water_sheet_colors, g_water_sheet_uvs, 1);
    quad.tex0 = GetEffectTextureDescriptor(0x16);
    quad.tex1 = 0xFF9000000260LL;
    quad.alpha = 0x8000000044LL;
    quad.clamp = GS_CLAMP_REPEAT;
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_ADD | GS_BLEND_FIXED(128));
    VU1_addGSregister(GS_REG_CLAMP, GS_CLAMP_REPEAT);
    VU1_addGSregister(GS_REG_TEX1, GS_TEX1_SMOOTH);
    VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(63) | GS_FAIL_COLOUR_AND_ALPHA | GS_DEPTH_CLOSER);
    inner_color = vars->grid_inner_color;
    outer_color = vars->grid_outer_color;
    t = 1.0f;
    {
        inner_color = FastTweenColor(0, inner_color, t);
        outer_color = FastTweenColor(0, outer_color, t);
        for (layer = 0; layer < 2; layer++) {
            int id = layer + 0x3F;
            VU1_addGSregister(GS_REG_TEX0, GetEffectTextureDescriptor(vars->texture_offset + id));
            for (y = vars->tile_size * -2.0f; y < vars->tile_size * 2.0f; y += vars->tile_size) {
                vertex_count = 0;
                for (x = vars->tile_size * -2.0f; x < vars->tile_size * 2.0f; x += vars->tile_size) {
                    float z;

                    g_water_sheet_fade_uvs[vertex_count].u = x / (vars->tile_size * 2.0f) * g_water_sheet_uv_scales[layer] + g_water_layer_uv_offsets[layer].u;
                    g_water_sheet_fade_uvs[vertex_count].v = y / (vars->tile_size * 2.0f) * g_water_sheet_uv_scales[layer] + g_water_layer_uv_offsets[layer].v;
                    g_water_sheet_fade_positions[vertex_count].x = x + g_camera_l09_state.pos[0] + 1.0f;
                    g_water_sheet_fade_positions[vertex_count].y = y + g_camera_l09_state.pos[1] + 1.0f;
                    z = g_water_sheet_z;
                    z += (float)(layer + 1) * 0.05f;
                    g_water_sheet_fade_positions[vertex_count].z = z;
                    i = vertex_count + 1;
                    g_water_sheet_fade_uvs[i].u = x / (vars->tile_size * 2.0f) * g_water_sheet_uv_scales[layer] + g_water_layer_uv_offsets[layer].u;
                    g_water_sheet_fade_uvs[i].v = (y + vars->tile_size) / (vars->tile_size * 2.0f) * g_water_sheet_uv_scales[layer] + g_water_layer_uv_offsets[layer].v;
                    g_water_sheet_fade_positions[i].x = x + g_camera_l09_state.pos[0] + 1.0f;
                    g_water_sheet_fade_positions[i].y = y + vars->tile_size + g_camera_l09_state.pos[1] + 1.0f;
                    g_water_sheet_fade_positions[i].z = z;
                    i = vertex_count + 2;
                    g_water_sheet_fade_uvs[i].u = (x + vars->tile_size) / (vars->tile_size * 2.0f) * g_water_sheet_uv_scales[layer] + g_water_layer_uv_offsets[layer].u;
                    g_water_sheet_fade_uvs[i].v = y / (vars->tile_size * 2.0f) * g_water_sheet_uv_scales[layer] + g_water_layer_uv_offsets[layer].v;
                    g_water_sheet_fade_positions[i].x = x + vars->tile_size + g_camera_l09_state.pos[0] + 1.0f;
                    g_water_sheet_fade_positions[i].y = y + g_camera_l09_state.pos[1] + 1.0f;
                    g_water_sheet_fade_positions[i].z = z;
                    i = vertex_count + 3;
                    g_water_sheet_fade_uvs[i].u = (x + vars->tile_size) / (vars->tile_size * 2.0f) * g_water_sheet_uv_scales[layer] + g_water_layer_uv_offsets[layer].u;
                    g_water_sheet_fade_uvs[i].v = (y + vars->tile_size) / (vars->tile_size * 2.0f) * g_water_sheet_uv_scales[layer] + g_water_layer_uv_offsets[layer].v;
                    g_water_sheet_fade_positions[i].x = x + vars->tile_size + g_camera_l09_state.pos[0] + 1.0f;
                    g_water_sheet_fade_positions[i].y = y + vars->tile_size + g_camera_l09_state.pos[1] + 1.0f;
                    g_water_sheet_fade_positions[i].z = z;
                    for (i = vertex_count; i < vertex_count + 4; i++) {
                        offset.x = g_water_sheet_fade_positions[i].x - g_camera_l09_state.pos[0];
                        offset.y = g_water_sheet_fade_positions[i].y - g_camera_l09_state.pos[1];
                        offset.z = g_water_sheet_fade_positions[i].z - g_camera_l09_state.pos[2];
                        offset.w = 1.0f;
                        t = vec_length_xy(&offset) / (vars->tile_size * 2.0f);
                        if (t > 1.0f) {
                            t = 1.0f;
                        }
                        g_water_sheet_fade_colors[i] = FastTweenColor(inner_color, outer_color, t);
                    }
                    vertex_count += 4;
                    if (vertex_count >= 0x40) {
                        raise_kernel_trap();
                    }
                }
                part_draw_glint_effect(vertex_count, g_water_sheet_fade_positions, g_water_sheet_fade_colors, g_water_sheet_fade_uvs, 1);
            }
        }
    }
    ((Fog *)g_fog_state)->f228 = saved_fog_228;
    ((Fog *)g_fog_state)->f22C = saved_fog_22c;
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
}
