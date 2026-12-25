#include "structs/camera_view.h"
#include "structs/moby.h"
#include "structs/world_quad.h"
#include "vector_math.h"

extern CameraView g_hero_l11_state_block[];
extern int g_glow_flare_disabled __attribute__((sda));
extern u32 g_glow_flare_sprite_a __attribute__((sda));
extern u32 g_glow_flare_sprite_b __attribute__((sda));
extern float g_glow_flare_size_a __attribute__((sda));
extern float g_glow_flare_size_b __attribute__((sda));
extern int g_glow_flare_color_a __attribute__((sda));
extern int g_glow_flare_color_b __attribute__((sda));
extern float g_glow_flare_distance __attribute__((sda));
extern void ref_L11_004507B0_00(WorldQuad *quad); /* gives a quad its default corners (assumed) */
extern long long GetEffectTextureDescriptor(int texture);
extern void euler_to_matrix(void *matrix, void *angles);
extern void vec_l11_scale_four(WorldQuad *quad, float scale); /* scales its corners */
extern void draw_world_quad(WorldQuad *quad, void *matrix, int);
extern void gfx_draw_billboard_quad(void *position, u32 texture, int color, int, float size, float, float roll);

/* Draws a glow at a position, facing the camera and offset units nearer to it, and two flares behind and before its
   owner. The owner's own data starts with the direction of the flares. flags chooses how the glow blends. */
void part_draw_glow_sprite_flares(void *center, u32 color, float size, int alpha, float roll, int texture, int flags,
                                  float offset, void *owner)
{
    WorldQuad quad;
    float matrix[16], rotation[4], to_camera[4], flare[4];
    Moby *moby = owner;
    void *direction = moby->pvars;
    float *position = center;

    u32 packed_color;
    ref_L11_004507B0_00(&quad);
    quad.tex0 = GetEffectTextureDescriptor(texture);
    quad.tex1 = TEX1_SMOOTH;
    quad.alpha = ((u64)flags << 2) | 0x8000000040ULL; /* 1: ALPHA_BLENDS, 2: ALPHA_ADDS */
    packed_color = color + (alpha << 24);
    quad.colors[3] = packed_color;
    quad.colors[2] = packed_color;
    quad.colors[1] = packed_color;
    quad.colors[0] = packed_color;
    quad.clamp = 0;

    rotation[3] = 0.0f;
    rotation[2] = mat_fast_helper_a(g_hero_l11_state_block->position[0] - position[0],
                                    g_hero_l11_state_block->position[1] - position[1]);
    rotation[1] = -mat_fast_helper_a(vec_distance_xy(center, g_hero_l11_state_block->position),
                                     g_hero_l11_state_block->position[2] - position[2]);
    rotation[0] = roll;
    euler_to_matrix(matrix, rotation);
    FastVecSub(to_camera, g_hero_l11_state_block->position, center);
    vec_scale_to_length(to_camera, to_camera, offset);
    matrix[12] = position[0] + to_camera[0];
    matrix[13] = position[1] + to_camera[1];
    matrix[14] = position[2] + to_camera[2];
    matrix[15] = 1.0f;
    vec_l11_scale_four(&quad, size);
    draw_world_quad(&quad, matrix, 0);
    if (g_glow_flare_disabled == 0) {
        vec_scale_to_length(flare, direction, g_glow_flare_distance);
        FastVecAdd(flare, moby->position, flare);
        gfx_draw_billboard_quad(flare, g_glow_flare_sprite_a, g_glow_flare_color_a, 1, g_glow_flare_size_a, 0.08f,
                                0.0f);
        vec_scale_to_length(flare, direction, -0.03f);
        FastVecAdd(flare, moby->position, flare);
        gfx_draw_billboard_quad(flare, g_glow_flare_sprite_b, g_glow_flare_color_b, 1, g_glow_flare_size_b, 0.08f,
                                0.0f);
    }
}
