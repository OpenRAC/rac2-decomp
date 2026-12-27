#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/world_quad.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/particles.h"

extern float g_beam_width_a __attribute__((sda));
extern float g_beam_width_b __attribute__((sda));
extern float g_beam_width_c __attribute__((sda));
extern float g_beam_width_d __attribute__((sda));
extern u32 g_beam_quad_texture_l30 __attribute__((sda));
extern float g_beam_glow_size_l30 __attribute__((sda));
extern u32 g_beam_quad_color_l30 __attribute__((sda));
extern u32 g_beam_alpha_a __attribute__((sda));
extern u32 g_beam_alpha_b __attribute__((sda));
extern u32 g_beam_alpha_c __attribute__((sda));
extern float g_beam_spin_speed __attribute__((sda));
extern float g_beam_back_offset_a __attribute__((sda));
extern float g_beam_back_offset_b __attribute__((sda));
extern u32 g_sign_sparkle_flags_a_l30 __attribute__((sda));
extern u32 g_sign_sparkle_flags_b_l30 __attribute__((sda));
extern u32 g_beam_start_color_red __attribute__((sda));
extern u32 g_beam_start_color_green __attribute__((sda));
extern u32 g_beam_start_color_blue __attribute__((sda));
extern u32 g_beam_start_color_alpha __attribute__((sda));
extern u32 g_beam_end_color_red __attribute__((sda));
extern u32 g_beam_end_color_green __attribute__((sda));
extern u32 g_beam_end_color_blue __attribute__((sda));
extern u32 g_beam_end_color_alpha __attribute__((sda));
extern u32 g_beam_alt_start_color_red __attribute__((sda));
extern u32 g_beam_alt_start_color_green __attribute__((sda));
extern u32 g_beam_alt_start_color_blue __attribute__((sda));
extern u32 g_beam_alt_end_color_red __attribute__((sda));
extern u32 g_beam_alt_end_color_green __attribute__((sda));
extern u32 g_beam_alt_end_color_blue __attribute__((sda));
extern u32 g_beam_color_red __attribute__((sda));
extern u32 g_beam_color_green __attribute__((sda));
extern u32 g_beam_color_blue __attribute__((sda));
extern float g_beam_base_length_a_l30 __attribute__((sda));
extern float g_beam_base_length_b_l30 __attribute__((sda));
extern CameraSystem g_camera_l30;
extern float g_beam_length_params[];


typedef struct {
    float direction[4];
    float pad10[3];
    float angle;
    float pad20[2];
    float scroll;
} BeamState;

/* Draws the glowing scrolling beam of the museum projectile as layered textured strips, then adds two glow sprites. */
void museum_projectile_draw_beam_us2(int unused0, int unused1, int unused2, int unused3,
                      int unused4, Moby *moby)
{
    WorldQuad quad;
    float delta[4], offset[4], center[4], width[4], base[4], temp[4];
    BeamState *state = moby->pvars;
    float *vertices;
    float *u_coords;
    float *v_coords;
    float angle, cosine, sine, glow;
    int i, j;
    part_reset_quad_record_c(&quad);
    gfx_init_quad_packet_state(&quad, g_sign_sparkle_flags_a_l30, 1, 0x80);
    vertices = quad.corners[1];
    u_coords = quad.uv[0];
    v_coords = quad.uv[0] + 1;
    quad.colors[1] = g_beam_start_color_alpha << 24;
    quad.colors[1] |= g_beam_start_color_blue << 16;
    quad.colors[1] |= g_beam_start_color_green << 8;
    quad.colors[1] |= g_beam_start_color_red;
    quad.colors[3] = g_beam_end_color_alpha << 24;
    quad.colors[3] |= g_beam_end_color_blue << 16;
    quad.colors[3] |= g_beam_end_color_green << 8;
    quad.colors[3] |= g_beam_end_color_red;
    quad.colors[0] = quad.colors[1];
    quad.colors[2] = quad.colors[3];
    quad.uv[0][0] = 0;
    quad.uv[0][1] = 0;
    quad.uv[1][0] = 0;
    quad.uv[1][1] = 1;
    quad.uv[2][0] = 1;
    quad.uv[2][1] = 0;
    quad.uv[3][0] = 1;
    quad.uv[3][1] = 1;
    {
        float *u_ptr = u_coords;
        for (i = 3; i >= 0; i--) {
            *u_ptr -= state->scroll;
            if (*u_ptr <= 7.0f)
                *u_ptr += 7.0f;
            u_ptr += 2;
        }
    }
    state->scroll += 0.1f;
    if (state->scroll >= 4.0f)
        state->scroll -= 4.0f;
    FastVecSub(delta, moby->position, g_camera_l30.pos);
    vec_scale_to_length(offset, state, -g_beam_back_offset_a);
    FastVecAdd(center, moby->position, offset);
    FastVecCross(width, delta, offset);
    vec_scale_to_length(width, width, g_beam_width_d);
    vec_scale_to_length(base, state, g_beam_length_params[0]);
    FastVecAdd(base, moby->position, base);
    FastVecAdd(quad.corners[0], base, width);
    FastVecSub(vertices, base, width);
    FastVecAdd(quad.corners[2], center, width);
    FastVecSub(quad.corners[3], center, width);
    draw_world_quad(&quad, 0, 0);
    quad.colors[0] = quad.colors[2];
    quad.colors[1] = quad.colors[3];
    quad.colors[2] = quad.colors[3] = 0x801010;
    qcopy(quad.corners[0], quad.corners[2]);
    qcopy(vertices, quad.corners[3]);
    FastVecAdd(quad.corners[2], quad.corners[2], offset);
    FastVecAdd(quad.corners[3], quad.corners[3], offset);
    draw_world_quad(&quad, 0, 0);
    vec_scale_to_length(offset, state, -g_beam_back_offset_b);
    quad.uv[0][0] = 0;
    quad.uv[0][1] = 0;
    quad.uv[1][0] = 0;
    quad.uv[1][1] = 1;
    quad.uv[2][0] = 1;
    quad.uv[2][1] = 0;
    quad.uv[3][0] = 1;
    quad.uv[3][1] = 1;
    angle = state->angle;
    cosine = FastCos(angle);
    sine = FastSin(angle);
    {
        float *v_ptr = v_coords;
        float *u_ptr = u_coords;
        for (j = 3; j >= 0; j--) {
            temp[0] = *u_ptr - 0.5f;
            temp[1] = *v_ptr - 0.5f;
            *u_ptr = temp[0] * cosine - temp[1] * sine;
            *v_ptr = temp[0] * sine + temp[1] * cosine;
            *u_ptr += 0.5f;
            *v_ptr += 0.5f;
            u_ptr += 2;
            v_ptr += 2;
        }
    }
    state->angle = FastAddRotations(state->angle, g_beam_spin_speed * DEG(1));
    gfx_init_quad_packet_state(&quad, g_sign_sparkle_flags_b_l30, 1, 0x80);
    quad.colors[1] = g_beam_alpha_a << 24;
    quad.colors[1] |= g_beam_alt_start_color_blue << 16;
    quad.colors[1] |= g_beam_alt_start_color_green << 8;
    quad.colors[1] |= g_beam_alt_start_color_red;
    quad.colors[3] = g_beam_alt_end_color_blue << 16;
    quad.colors[3] |= g_beam_alt_end_color_green << 8;
    quad.colors[3] |= g_beam_alt_end_color_red;
    quad.clamp = 5;
    quad.colors[0] = quad.colors[1];
    quad.colors[2] = quad.colors[3];
    vec_scale_to_length(width, width, g_beam_width_a);
    vec_scale_to_length(base, state, g_beam_length_params[0]);
    FastVecAdd(base, moby->position, base);
    FastVecAdd(quad.corners[0], base, width);
    FastVecSub(vertices, base, width);
    FastVecAdd(center, base, offset);
    FastVecAdd(center, center, offset);
    FastVecAdd(quad.corners[2], center, width);
    FastVecSub(quad.corners[3], center, width);
    draw_world_quad(&quad, 0, 0);
    quad.colors[1] = g_beam_alpha_a << 24;
    quad.colors[1] |= g_beam_alt_start_color_blue << 16;
    quad.colors[1] |= g_beam_alt_start_color_green << 8;
    quad.colors[1] |= g_beam_alt_start_color_red;
    quad.colors[3] = g_beam_alt_end_color_blue << 16;
    quad.colors[3] |= g_beam_alt_end_color_green << 8;
    quad.colors[3] |= g_beam_alt_end_color_red;
    quad.colors[0] = quad.colors[1];
    quad.colors[2] = quad.colors[3];
    vec_scale_to_length(width, width, g_beam_width_b);
    vec_scale_to_length(base, state, g_beam_base_length_a_l30);
    FastVecAdd(base, moby->position, base);
    FastVecAdd(quad.corners[0], base, width);
    FastVecSub(vertices, base, width);
    FastVecAdd(center, base, offset);
    FastVecAdd(center, center, offset);
    FastVecAdd(quad.corners[2], center, width);
    FastVecSub(quad.corners[3], center, width);
    draw_world_quad(&quad, 0, 0);
    quad.colors[1] = g_beam_alpha_c << 24;
    quad.colors[1] |= g_beam_alt_start_color_blue << 16;
    quad.colors[1] |= g_beam_alt_start_color_green << 8;
    quad.colors[1] |= g_beam_alt_start_color_red;
    quad.colors[3] = g_beam_alt_end_color_blue << 16;
    quad.colors[3] |= g_beam_alt_end_color_green << 8;
    quad.colors[3] |= g_beam_alt_end_color_red;
    quad.colors[0] = quad.colors[1];
    quad.colors[2] = quad.colors[3];
    vec_scale_to_length(width, width, g_beam_width_c);
    vec_scale_to_length(base, state, g_beam_base_length_a_l30);
    FastVecAdd(base, moby->position, base);
    FastVecAdd(quad.corners[0], base, width);
    FastVecSub(vertices, base, width);
    FastVecAdd(center, base, offset);
    FastVecAdd(center, center, offset);
    FastVecAdd(quad.corners[2], center, width);
    FastVecSub(quad.corners[3], center, width);
    draw_world_quad(&quad, 0, 0);
    quad.colors[1] = g_beam_alpha_b << 24;
    quad.colors[1] |= g_beam_color_blue << 16;
    quad.colors[1] |= g_beam_color_green << 8;
    quad.colors[1] |= g_beam_color_red;
    quad.colors[3] = g_beam_alt_end_color_blue << 16;
    quad.colors[3] |= g_beam_alt_end_color_green << 8;
    quad.colors[3] |= g_beam_alt_end_color_red;
    quad.colors[0] = quad.colors[1];
    quad.colors[2] = quad.colors[3];
    vec_scale_to_length(width, width, g_beam_width_a);
    vec_scale_to_length(base, state, g_beam_base_length_b_l30);
    FastVecAdd(base, moby->position, base);
    FastVecAdd(quad.corners[0], base, width);
    FastVecSub(vertices, base, width);
    vec_scale_to_length(offset, state, -0.6f);
    FastVecAdd(center, base, offset);
    FastVecAdd(center, center, offset);
    FastVecAdd(quad.corners[2], center, width);
    FastVecSub(quad.corners[3], center, width);
    draw_world_quad(&quad, 0, 0);
    gfx_draw_billboard_quad(moby->position, g_beam_quad_texture_l30, g_beam_quad_color_l30, 1,
                   g_beam_glow_size_l30, 0.08f, math_random_angle());
    glow = g_beam_glow_size_l30;
    glow *= 0.4f;
    gfx_draw_billboard_quad(moby->position, g_beam_quad_texture_l30, 0x80808080, 1,
                   glow, 0.08f, math_random_angle());
}
