#include "common.h"
#include "structs/camera.h"
#include "enums/level.h"
#include "enums/game_mode.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/world_quad.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/vector.h"

/* Adapted from RAC1 draw_beam_anchor_camera_facing_quads (OpenRAC, GPL-3.0). */
extern CameraSystem g_camera;
extern Vec4 g_anchor_glow_level_offsets[4] __attribute__((sda));
extern float g_anchor_glow_level_uv_u[8] __attribute__((sda));
/* V is the suffix view of the interleaved UV table. */
extern float g_anchor_glow_level_uv_v[] MACRO_ADDR;
extern u32 g_anchor_glow_level_color __attribute__((sda));
extern u32 g_ribbon_halo_color __attribute__((sda));
extern float g_anchor_glow_level_size_small __attribute__((sda));
extern float g_anchor_glow_level_size_large __attribute__((sda));
extern int g_current_map_index, g_current_game_mode;
extern Vec4 g_beam_level_params_first[], g_beam_level_params_second[];
/* Draws two camera-facing glow squares at the end of the beam (level-specific version). */
void beam_draw_anchor_glow_level(Moby *moby) {
    WorldQuad quad;
    Vec4 basis[4];
    Vec4 *vars = moby->pvars;
    float size;
    int i;
    if (g_current_map_index == LEVEL_OOZLA && g_current_game_mode == GAME_MODE_CUTSCENE) vars = g_beam_level_params_first;
    if (g_current_map_index == LEVEL_YEEDIL && g_current_game_mode == GAME_MODE_CUTSCENE) vars = g_beam_level_params_second;
    quad.tex0 = GetEffectTextureDescriptor(11);
    quad.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    quad.tex1 = GS_TEX1_SMOOTH;
    quad.clamp = GS_CLAMP_REPEAT;
    FastVecSub(&basis[3], g_camera.pos, vars);
    vec_scale_to_length(&basis[3], &basis[3], 0.3f);
    FastVecAdd(&basis[3], &basis[3], vars);
    basis[3].f[3] = 1.0f;
    FastVecSub(basis, g_camera.pos, &basis[3]);
    vec_scale_to_length(basis, basis, 1.0f);
    FastVecCross(&basis[1], basis, g_hero.gravity_dir);
    vec_scale_to_length(&basis[1], &basis[1], -1.0f);
    FastVecCross(&basis[2], &basis[1], basis);
    quad.colors[3] = g_anchor_glow_level_color;
    quad.colors[2] = g_anchor_glow_level_color;
    quad.colors[1] = g_anchor_glow_level_color;
    quad.colors[0] = g_anchor_glow_level_color;
    size = g_anchor_glow_level_size_small + math_random_signed_float_range(0.0f, 0.025f);
    for (i = 0; i < 4; i++) {
        FastVecScale((Vec4 *)quad.corners[i], &g_anchor_glow_level_offsets[i], size);
        transform_vector((Vec4 *)quad.corners[i], (Vec4 *)quad.corners[i], basis);
        quad.uv[i][0] = g_anchor_glow_level_uv_u[2 * i];
        quad.uv[i][1] = g_anchor_glow_level_uv_v[2 * i];
    }
    draw_world_quad(&quad, 0, 0);
    quad.colors[3] = g_ribbon_halo_color;
    quad.colors[2] = g_ribbon_halo_color;
    quad.colors[1] = g_ribbon_halo_color;
    quad.colors[0] = g_ribbon_halo_color;
    size = g_anchor_glow_level_size_large + math_random_signed_float_range(0.0f, 0.05f);
    for (i = 0; i < 4; i++) {
        FastVecScale((Vec4 *)quad.corners[i], &g_anchor_glow_level_offsets[i], size);
        transform_vector((Vec4 *)quad.corners[i], (Vec4 *)quad.corners[i], basis);
        quad.uv[i][0] = g_anchor_glow_level_uv_u[2 * i];
        quad.uv[i][1] = g_anchor_glow_level_uv_v[2 * i];
    }
    draw_world_quad(&quad, 0, 0);
}
