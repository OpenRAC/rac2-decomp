#include "common.h"

typedef int TI128 __attribute__((mode(TI)));
typedef union { TI128 q; struct { f32 x, y, z, w; } f; } V;
typedef struct { V rows[8]; } Transform;

/* A GS sprite packet: four corners, their colours and texture coordinates, then its registers. */
typedef struct {
    V v[4];            /* 0x00 */
    u32 color[4];      /* 0x40 */
    f32 uv[4][2];      /* 0x50 */
    u64 reg[4];        /* 0x70 */
} Packet;

typedef struct {
    s32 transform;     /* 0x00: index into D_L12_001B2F8C[0] */
    f32 phase;         /* 0x04 */
    u8 pad08[0x34 - 0x08];
    f32 position;      /* 0x34 */
    u8 pad38[0x4C - 0x38];
    s32 hit;           /* 0x4C */
    u8 pad50[0x54 - 0x50];
    s32 target;        /* 0x54 */
} Vars;

typedef struct {
    u8 pad00[0x68];
    Vars *vars;        /* 0x68 */
} Moby;

extern Transform *g_path_waypoint_table[] __attribute__((sda));
extern u32 g_barrier_quad_color __attribute__((sda));
extern f32 g_barrier_l12_uv_table[4][2] MACRO_ADDR;
extern f32 D_L12_001B1B30_gp[4][2] SDATA(D_L12_001B1B30) __attribute__((sda));
extern s32 g_barrier_texture_id __attribute__((sda));
extern s32 g_barrier_gs_state_a __attribute__((sda));
extern s32 g_barrier_gs_state_b __attribute__((sda));
extern f32 g_barrier_strip_retreat __attribute__((sda));
extern f32 g_barrier_strip_advance __attribute__((sda));
extern f32 g_barrier_strip_half_width __attribute__((sda));
extern f32 g_barrier_strip_phase_step __attribute__((sda));
extern u32 g_barrier_next_quad_color __attribute__((sda));
extern V g_line_end_point;
extern V g_hero_prev_position;

extern void euler_to_matrix(void *, void *);
extern u64 GetEffectTextureDescriptor(s32);
extern void matrix_mul_vec3(void *, void *, void *);
extern void transform_vector(void *, void *, void *);
extern f32 FastVecLength(void *);
extern f32 func_L00_002EE290(void *);
extern s32 CollLine(void *, void *, s32, s32, s32);
extern void FastVecSub(void *, void *, void *);
extern void FastVecCross(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, f32);
extern void FastVecAdd(void *, void *, void *);
extern void draw_world_quad(void *, s32, s32);
extern void lerp_vector(void *, void *, void *, f32);

/* Copies the 128-bit vector at src to dst. */
static __inline__ void CopyVector(V *dst, V *src)
{
    qcopy(dst, src);
}

/* Draws the barrier field as a row of glowing strips. Strips near the hero are cut short or skipped. */
void gfx_draw_barrier_field_strips(Moby *self)
{
    Packet quad;
    V offset_matrix[4], zero_angles, low, high, length_axis;
    V left_near, left_far, right_near, right_far, full_right_near, side, to_hero, across, span;
    Packet glow_quad;
    Vars *pvars = self->vars;
    s32 i, j, clipped;
    f32 phase, phase_step, strip_pos, axis_length, next_phase, gap_behind, gap_ahead, clipped_length;

    zero_angles.q = 0;
    zero_angles.f.w = 1.0f;
    euler_to_matrix(offset_matrix, &zero_angles);
    CopyVector(&offset_matrix[3], &g_path_waypoint_table[0][pvars->transform].rows[3]);
    for (i = 0; i < 4; i++) {
        quad.color[i] = g_barrier_quad_color;
        quad.uv[i][0] = D_L12_001B1B30_gp[i][0];
        quad.uv[i][1] = g_barrier_l12_uv_table[i][1];
        if (i < 2)
            quad.v[i].f.y = -quad.v[i].f.y;
        if (i & 1)
            quad.v[i].f.z = -quad.v[i].f.z;
        quad.v[i].f.z += 0.25f;
    }
    quad.reg[1] = GetEffectTextureDescriptor(g_barrier_texture_id);
    low.q = 0;
    high.q = 0;
    quad.reg[2] = 0xFF9000000260ULL;
    quad.reg[0] = 0;
    quad.reg[3] = ((u64)g_barrier_gs_state_a << 2) | ((u64)g_barrier_gs_state_b << 6) | 0x8000000000ULL;
    low.f.y = -1.0f;
    low.f.w = 1.0f;
    high.f.y = 1.0f;
    high.f.w = 1.0f;
    if (pvars->position > 1.0f)
        pvars->position = 1.0f;
    else if (pvars->position < -1.0f)
        pvars->position = -1.0f;
    phase = pvars->phase;
    pvars->phase = phase + 0.008333334f;
    if (pvars->phase > 1.0f)
        pvars->phase -= 1.0f;
    phase_step = 0.5f / g_path_waypoint_table[0][pvars->transform].rows[2].f.x;
    for (i = 3; i >= 0; i--)
        quad.v[i].f.w = 0.0f;
    for (strip_pos = -1.0f; strip_pos <= 1.0f; strip_pos += 0.05f) {
        clipped = 0;
        length_axis.q = 0;
        length_axis.f.z = 1.0f;
        length_axis.f.w = 1.0f;
        matrix_mul_vec3(&length_axis, &length_axis, &g_path_waypoint_table[0][pvars->transform]);
        axis_length = FastVecLength(&length_axis);
        if (pvars->target != -1) {
            gap_behind = 2.3f;
            gap_ahead = 7.0f;
        } else {
            gap_behind = g_barrier_strip_retreat;
            gap_ahead = g_barrier_strip_advance;
        }
        if (pvars->hit) {
            if (pvars->position - gap_behind / axis_length * 1.5f <= strip_pos) {
                if (pvars->position + gap_ahead / axis_length * 0.5f > strip_pos) {
                    if (pvars->target == -1)
                        continue;
                    clipped = 1;
                }
            }
        }
        CopyVector(&left_near, &low);
        CopyVector(&left_far, &low);
        CopyVector(&right_near, &high);
        CopyVector(&right_far, &high);
        left_near.f.z = strip_pos;
        right_near.f.z = strip_pos;
        left_far.f.z = strip_pos + 0.01f;
        right_far.f.z = strip_pos + 0.01f;
        matrix_mul_vec3(&left_near, &left_near, &g_path_waypoint_table[0][pvars->transform]);
        matrix_mul_vec3(&left_far, &left_far, &g_path_waypoint_table[0][pvars->transform]);
        matrix_mul_vec3(&right_near, &right_near, &g_path_waypoint_table[0][pvars->transform]);
        matrix_mul_vec3(&right_far, &right_far, &g_path_waypoint_table[0][pvars->transform]);
        transform_vector(&left_near, &left_near, offset_matrix);
        transform_vector(&left_far, &left_far, offset_matrix);
        transform_vector(&right_near, &right_near, offset_matrix);
        transform_vector(&right_far, &right_far, offset_matrix);
        if (clipped) {
            CopyVector(&full_right_near, &right_near);
            if (CollLine(&left_near, &right_near, 2, 0, 0)) {
                CopyVector(&right_near, &g_line_end_point);
                CopyVector(&right_far, &g_line_end_point);
            }
        }
        FastVecSub(&to_hero, &g_hero_prev_position, &left_near);
        clipped_length = 0.0f;
        FastVecSub(&across, &right_near, &left_near);
        FastVecCross(&side, &to_hero, &across);
        vec_scale_to_length(&side, &side, 1.0f);
        vec_scale_to_length(&quad.v[0], &side, g_barrier_strip_half_width);
        vec_scale_to_length(&quad.v[1], &side, -g_barrier_strip_half_width);
        vec_scale_to_length(&quad.v[2], &side, g_barrier_strip_half_width);
        vec_scale_to_length(&quad.v[3], &side, -g_barrier_strip_half_width);
        FastVecAdd(&quad.v[0], &quad.v[0], &left_near);
        FastVecAdd(&quad.v[1], &quad.v[1], &left_near);
        FastVecAdd(&quad.v[2], &quad.v[2], &right_near);
        FastVecAdd(&quad.v[3], &quad.v[3], &right_near);
        draw_world_quad(&quad, 0, 1);
        if (clipped) {
            FastVecSub(&span, &quad.v[2], &quad);
            clipped_length = func_L00_002EE290(&span);
            CopyVector(&right_near, &full_right_near);
            vec_scale_to_length(&quad.v[0], &side, g_barrier_strip_half_width);
            vec_scale_to_length(&quad.v[1], &side, -g_barrier_strip_half_width);
            vec_scale_to_length(&quad.v[2], &side, g_barrier_strip_half_width);
            vec_scale_to_length(&quad.v[3], &side, -g_barrier_strip_half_width);
            FastVecAdd(&quad.v[0], &quad.v[0], &left_near);
            FastVecAdd(&quad.v[1], &quad.v[1], &left_near);
            FastVecAdd(&quad.v[2], &quad.v[2], &right_near);
            FastVecAdd(&quad.v[3], &quad.v[3], &right_near);
        }
        next_phase = phase + phase_step;
        glow_quad = quad;
        lerp_vector(&glow_quad.v[0], &quad.v[0], &quad.v[2], pvars->phase);
        lerp_vector(&glow_quad.v[2], &quad.v[0], &quad.v[2], pvars->phase + g_barrier_strip_phase_step);
        lerp_vector(&glow_quad.v[1], &quad.v[1], &quad.v[3], pvars->phase);
        lerp_vector(&glow_quad.v[3], &quad.v[1], &quad.v[3], pvars->phase + g_barrier_strip_phase_step);
        for (j = 3; j >= 0; j--)
            glow_quad.color[j] = g_barrier_next_quad_color;
        phase = next_phase;
        if (next_phase > 0.0f)
            phase = next_phase - 1.0f;
        if (clipped) {
            FastVecSub(&span, &glow_quad, &quad);
            if (clipped_length <= func_L00_002EE290(&span))
                continue;
        }
        draw_world_quad(&glow_quad, 0, 1);
    }
}
