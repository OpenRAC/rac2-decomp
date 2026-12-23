#include "common.h"

extern float g_laser_beam_width_a __attribute__((sda));
extern float g_laser_beam_width_b __attribute__((sda));
extern float g_laser_beam_width_c __attribute__((sda));
extern float g_laser_beam_width_d __attribute__((sda));
extern u32 g_laser_billboard_texture __attribute__((sda));
extern float g_laser_glow_size __attribute__((sda));
extern u32 g_laser_billboard_color __attribute__((sda));
extern u32 g_laser_alpha_a __attribute__((sda));
extern u32 g_laser_alpha_b __attribute__((sda));
extern u32 g_laser_alpha_c __attribute__((sda));
extern float g_laser_spin_degrees __attribute__((sda));
extern float g_laser_offset_a __attribute__((sda));
extern float g_laser_offset_b __attribute__((sda));
extern u32 g_laser_quad_state_a __attribute__((sda));
extern u32 g_laser_quad_state_b __attribute__((sda));
extern u32 g_laser_color_a_red __attribute__((sda));
extern u32 g_laser_color_a_green __attribute__((sda));
extern u32 g_laser_color_a_blue __attribute__((sda));
extern u32 g_laser_color_a_alpha __attribute__((sda));
extern u32 g_laser_color_b_red __attribute__((sda));
extern u32 g_laser_color_b_green __attribute__((sda));
extern u32 g_laser_color_b_blue __attribute__((sda));
extern u32 g_laser_color_b_alpha __attribute__((sda));
extern u32 g_laser_color_c_red __attribute__((sda));
extern u32 g_laser_color_c_green __attribute__((sda));
extern u32 g_laser_color_c_blue __attribute__((sda));
extern u32 g_laser_color_d_red __attribute__((sda));
extern u32 g_laser_color_d_green __attribute__((sda));
extern u32 g_laser_color_d_blue __attribute__((sda));
extern u32 g_laser_color_e_red __attribute__((sda));
extern u32 g_laser_color_e_green __attribute__((sda));
extern u32 g_laser_color_e_blue __attribute__((sda));
extern float g_laser_base_length_a __attribute__((sda));
extern float g_laser_base_length_b __attribute__((sda));
extern char g_hero_prev_position[];
extern float g_laser_base_length_c[];
extern void ref_L12_00429ED8_00(void *);
extern void gfx_init_quad_packet_state(void *, int, int, int);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecCross(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void draw_world_quad(void *, int, int);
extern float math_fast_sin_or_cos_a(float);
extern float math_fast_sin_or_cos_b(float);
extern float FastAddRotations(float, float);
extern float math_random_angle(void);
extern void gfx_draw_billboard_quad(void *, int, int, int, float, float, float);

typedef struct {
    float vertices[4][4];
    u32 colors[4];
    union { float uv[8]; u32 bits[8]; } tex;
    u64 flags;
    char pad[0x18];
} RenderQuad;

typedef struct {
    float direction[4];
    float pad10[3];
    float angle;
    float pad20[2];
    float scroll;
} BeamState;

/* Draws a glowing laser beam from flat strips with a scrolling texture and a spinning glow at its end. */
void gfx_draw_laser_beam(int unused0, int unused1, int unused2, int unused3,
                      int unused4, char *moby)
{
    RenderQuad quad;
    float from_hero[4], tip_offset[4], end_center[4], half_width[4], start_center[4], centered_uv[4];
    BeamState *beam = *(BeamState **)(moby + 0x68);
    float *second_vertex;
    float *tex_u;
    float *tex_v;
    float angle, cosine, sine, inner_size;
    int i, j;
    ref_L12_00429ED8_00(&quad);
    gfx_init_quad_packet_state(&quad, g_laser_quad_state_a, 1, 0x80);
    second_vertex = quad.vertices[1];
    tex_u = quad.tex.uv;
    tex_v = quad.tex.uv + 1;
    quad.colors[1] = g_laser_color_a_alpha << 24;
    quad.colors[1] |= g_laser_color_a_blue << 16;
    quad.colors[1] |= g_laser_color_a_green << 8;
    quad.colors[1] |= g_laser_color_a_red;
    quad.colors[3] = g_laser_color_b_alpha << 24;
    quad.colors[3] |= g_laser_color_b_blue << 16;
    quad.colors[3] |= g_laser_color_b_green << 8;
    quad.colors[3] |= g_laser_color_b_red;
    quad.colors[0] = quad.colors[1];
    quad.colors[2] = quad.colors[3];
    quad.tex.bits[0] = 0;
    quad.tex.bits[1] = 0;
    quad.tex.bits[2] = 0;
    quad.tex.uv[3] = 1;
    quad.tex.uv[4] = 1;
    quad.tex.bits[5] = 0;
    quad.tex.uv[6] = 1;
    quad.tex.uv[7] = 1;
    {
        float *u_coord = tex_u;
        for (i = 3; i >= 0; i--) {
            *u_coord -= beam->scroll;
            if (*u_coord <= 7.0f)
                *u_coord += 7.0f;
            u_coord += 2;
        }
    }
    /* Advances the offset that the loop above subtracts from the texture U coordinates; it wraps
       at 4. */
    beam->scroll += 0.1f;
    if (beam->scroll >= 4.0f)
        beam->scroll -= 4.0f;
    FastVecSub(from_hero, moby + 0x10, g_hero_prev_position);
    vec_scale_to_length(tip_offset, beam, -g_laser_offset_a);
    FastVecAdd(end_center, moby + 0x10, tip_offset);
    FastVecCross(half_width, from_hero, tip_offset);
    vec_scale_to_length(half_width, half_width, g_laser_beam_width_d);
    vec_scale_to_length(start_center, beam, g_laser_base_length_c[0]);
    FastVecAdd(start_center, moby + 0x10, start_center);
    FastVecAdd(quad.vertices[0], start_center, half_width);
    FastVecSub(second_vertex, start_center, half_width);
    FastVecAdd(quad.vertices[2], end_center, half_width);
    FastVecSub(quad.vertices[3], end_center, half_width);
    draw_world_quad(&quad, 0, 0);
    quad.colors[0] = quad.colors[2];
    quad.colors[1] = quad.colors[3];
    quad.colors[2] = quad.colors[3] = 0x202020;
    qcopy(quad.vertices[0], quad.vertices[2]);
    qcopy(second_vertex, quad.vertices[3]);
    FastVecAdd(quad.vertices[2], quad.vertices[2], tip_offset);
    FastVecAdd(quad.vertices[3], quad.vertices[3], tip_offset);
    draw_world_quad(&quad, 0, 0);
    vec_scale_to_length(tip_offset, beam, -g_laser_offset_b);
    quad.tex.bits[0] = 0;
    quad.tex.bits[1] = 0;
    quad.tex.bits[2] = 0;
    quad.tex.uv[3] = 1;
    quad.tex.uv[4] = 1;
    quad.tex.bits[5] = 0;
    quad.tex.uv[6] = 1;
    quad.tex.uv[7] = 1;
    /* The second set of strips uses the same UVs rotated about their middle by the beam's spin
       angle. */
    angle = beam->angle;
    cosine = math_fast_sin_or_cos_a(angle);
    sine = math_fast_sin_or_cos_b(angle);
    {
        float *v_coord = tex_v;
        float *u_coord = tex_u;
        for (j = 3; j >= 0; j--) {
            centered_uv[0] = *u_coord - 0.5f;
            centered_uv[1] = *v_coord - 0.5f;
            *u_coord = centered_uv[0] * cosine - centered_uv[1] * sine;
            *v_coord = centered_uv[0] * sine + centered_uv[1] * cosine;
            *u_coord += 0.5f;
            *v_coord += 0.5f;
            u_coord += 2;
            v_coord += 2;
        }
    }
    beam->angle = FastAddRotations(beam->angle, g_laser_spin_degrees * 0.017453294f);
    gfx_init_quad_packet_state(&quad, g_laser_quad_state_b, 1, 0x80);
    quad.colors[1] = g_laser_alpha_a << 24;
    quad.colors[1] |= g_laser_color_c_blue << 16;
    quad.colors[1] |= g_laser_color_c_green << 8;
    quad.colors[1] |= g_laser_color_c_red;
    quad.colors[3] = g_laser_color_d_blue << 16;
    quad.colors[3] |= g_laser_color_d_green << 8;
    quad.colors[3] |= g_laser_color_d_red;
    quad.flags = 5;
    quad.colors[0] = quad.colors[1];
    quad.colors[2] = quad.colors[3];
    vec_scale_to_length(half_width, half_width, g_laser_beam_width_a);
    vec_scale_to_length(start_center, beam, g_laser_base_length_c[0]);
    FastVecAdd(start_center, moby + 0x10, start_center);
    FastVecAdd(quad.vertices[0], start_center, half_width);
    FastVecSub(second_vertex, start_center, half_width);
    FastVecAdd(end_center, start_center, tip_offset);
    FastVecAdd(end_center, end_center, tip_offset);
    FastVecAdd(quad.vertices[2], end_center, half_width);
    FastVecSub(quad.vertices[3], end_center, half_width);
    draw_world_quad(&quad, 0, 0);
    quad.colors[1] = g_laser_alpha_a << 24;
    quad.colors[1] |= g_laser_color_c_blue << 16;
    quad.colors[1] |= g_laser_color_c_green << 8;
    quad.colors[1] |= g_laser_color_c_red;
    quad.colors[3] = g_laser_color_d_blue << 16;
    quad.colors[3] |= g_laser_color_d_green << 8;
    quad.colors[3] |= g_laser_color_d_red;
    quad.colors[0] = quad.colors[1];
    quad.colors[2] = quad.colors[3];
    vec_scale_to_length(half_width, half_width, g_laser_beam_width_b);
    vec_scale_to_length(start_center, beam, g_laser_base_length_a);
    FastVecAdd(start_center, moby + 0x10, start_center);
    FastVecAdd(quad.vertices[0], start_center, half_width);
    FastVecSub(second_vertex, start_center, half_width);
    FastVecAdd(end_center, start_center, tip_offset);
    FastVecAdd(end_center, end_center, tip_offset);
    FastVecAdd(quad.vertices[2], end_center, half_width);
    FastVecSub(quad.vertices[3], end_center, half_width);
    draw_world_quad(&quad, 0, 0);
    quad.colors[1] = g_laser_alpha_c << 24;
    quad.colors[1] |= g_laser_color_c_blue << 16;
    quad.colors[1] |= g_laser_color_c_green << 8;
    quad.colors[1] |= g_laser_color_c_red;
    quad.colors[3] = g_laser_color_d_blue << 16;
    quad.colors[3] |= g_laser_color_d_green << 8;
    quad.colors[3] |= g_laser_color_d_red;
    quad.colors[0] = quad.colors[1];
    quad.colors[2] = quad.colors[3];
    vec_scale_to_length(half_width, half_width, g_laser_beam_width_c);
    vec_scale_to_length(start_center, beam, g_laser_base_length_a);
    FastVecAdd(start_center, moby + 0x10, start_center);
    FastVecAdd(quad.vertices[0], start_center, half_width);
    FastVecSub(second_vertex, start_center, half_width);
    FastVecAdd(end_center, start_center, tip_offset);
    FastVecAdd(end_center, end_center, tip_offset);
    FastVecAdd(quad.vertices[2], end_center, half_width);
    FastVecSub(quad.vertices[3], end_center, half_width);
    draw_world_quad(&quad, 0, 0);
    quad.colors[1] = g_laser_alpha_b << 24;
    quad.colors[1] |= g_laser_color_e_blue << 16;
    quad.colors[1] |= g_laser_color_e_green << 8;
    quad.colors[1] |= g_laser_color_e_red;
    quad.colors[3] = g_laser_color_d_blue << 16;
    quad.colors[3] |= g_laser_color_d_green << 8;
    quad.colors[3] |= g_laser_color_d_red;
    quad.colors[0] = quad.colors[1];
    quad.colors[2] = quad.colors[3];
    vec_scale_to_length(half_width, half_width, g_laser_beam_width_a);
    vec_scale_to_length(start_center, beam, g_laser_base_length_b);
    FastVecAdd(start_center, moby + 0x10, start_center);
    FastVecAdd(quad.vertices[0], start_center, half_width);
    FastVecSub(second_vertex, start_center, half_width);
    vec_scale_to_length(tip_offset, beam, -0.6f);
    FastVecAdd(end_center, start_center, tip_offset);
    FastVecAdd(end_center, end_center, tip_offset);
    FastVecAdd(quad.vertices[2], end_center, half_width);
    FastVecSub(quad.vertices[3], end_center, half_width);
    draw_world_quad(&quad, 0, 0);
    gfx_draw_billboard_quad(moby + 0x10, g_laser_billboard_texture, g_laser_billboard_color, 1,
                   g_laser_glow_size, 0.08f, math_random_angle());
    inner_size = g_laser_glow_size;
    inner_size *= 0.4f;
    gfx_draw_billboard_quad(moby + 0x10, g_laser_billboard_texture, 0x80808080, 1,
                   inner_size, 0.08f, math_random_angle());
}
