/* gfx_draw_barrier_field_strips_pal, the PAL copy of gfx_draw_barrier_field_strips: the same C, where 0.008333334f becomes
 * 0.010000001f. */
#include "common.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/render.h"
#include "game/collision.h"
#include "structs/gs_packet.h"

typedef union { VecQuad q; struct { f32 x, y, z, w; } f; } V;
typedef struct { V rows[8]; } Transform;

/* A GS sprite packet: four corners, their colours and texture coordinates, then its registers. */
typedef struct {
    V v[4];            /* 0x00 */
    u32 color[4];      /* 0x40 */
    f32 uv[4][2];      /* 0x50 */
    u64 reg[4];        /* 0x70 */
} GfxBarrierFieldPacket;

typedef struct {
    s32 transform;     /* 0x00: index into g_cuboids_l12[0] */
    f32 phase;         /* 0x04 */
    u8 pad08[0x34 - 0x08];
    f32 position;      /* 0x34 */
    u8 pad38[0x4C - 0x38];
    s32 hit;           /* 0x4C */
    u8 pad50[0x54 - 0x50];
    s32 target;        /* 0x54 */
} GfxBarrierFieldVars;

extern Transform *g_cuboids_l12[] __attribute__((sda));
extern u32 g_barrier_quad_color __attribute__((sda));
extern f32 g_barrier_uv_table_l12[4][2] MACRO_ADDR;
extern f32 g_barrier_l12_uv_table_gp[4][2] SDATA(D_L12_001B1B30) __attribute__((sda));
extern s32 g_barrier_texture_id __attribute__((sda));
extern s32 g_barrier_gs_state_a __attribute__((sda));
extern s32 g_barrier_gs_state_b __attribute__((sda));
extern f32 g_barrier_strip_retreat __attribute__((sda));
extern f32 g_barrier_strip_advance __attribute__((sda));
extern f32 g_barrier_strip_half_width __attribute__((sda));
extern f32 g_barrier_strip_phase_step __attribute__((sda));
extern u32 g_barrier_next_quad_color __attribute__((sda));
extern CollisionHit g_collision_hit_l12;
extern CameraSystem g_camera_l12;


static __inline__ void CopyVector(V *dst, V *src)
{
    qcopy(dst, src);
}

/* Draws the barrier field as a row of scrolling light strips, cutting each strip short where the
   hero or a wall blocks it (PAL: 50 Hz phase step). */
void gfx_draw_barrier_field_strips_pal(Moby *self)
{
    GfxBarrierFieldPacket quad;
    V offset_matrix[4], zero_angles, low, high, length_axis;
    V left_near, left_far, right_near, right_far, full_right_near, side, to_hero, across, span;
    GfxBarrierFieldPacket glow_quad;
    GfxBarrierFieldVars *vars = self->pvars;
    s32 i, j, clipped;
    f32 phase, phase_step, strip_pos, axis_length, next_phase, gap_behind, gap_ahead, clipped_length;

    zero_angles.q = 0;
    zero_angles.f.w = 1.0f;
    euler_to_matrix(offset_matrix, &zero_angles);
    CopyVector(&offset_matrix[3], &g_cuboids_l12[0][vars->transform].rows[3]);
    for (i = 0; i < 4; i++) {
        quad.color[i] = g_barrier_quad_color;
        quad.uv[i][0] = g_barrier_l12_uv_table_gp[i][0];
        quad.uv[i][1] = g_barrier_uv_table_l12[i][1];
        if (i < 2)
            quad.v[i].f.y = -quad.v[i].f.y;
        if (i & 1)
            quad.v[i].f.z = -quad.v[i].f.z;
        quad.v[i].f.z += 0.25f;
    }
    quad.reg[1] = GetEffectTextureDescriptor(g_barrier_texture_id);
    low.q = 0;
    high.q = 0;
    quad.reg[2] = GS_TEX1_SMOOTH;
    quad.reg[0] = 0;
    quad.reg[3] = ((u64)g_barrier_gs_state_a << 2) | ((u64)g_barrier_gs_state_b << 6) | 0x8000000000ULL;
    low.f.y = -1.0f;
    low.f.w = 1.0f;
    high.f.y = 1.0f;
    high.f.w = 1.0f;
    if (vars->position > 1.0f)
        vars->position = 1.0f;
    else if (vars->position < -1.0f)
        vars->position = -1.0f;
    phase = vars->phase;
    vars->phase = phase + PAL_SPEED(PER_SEC_SQ(30));
    if (vars->phase > 1.0f)
        vars->phase -= 1.0f;
    phase_step = 0.5f / g_cuboids_l12[0][vars->transform].rows[2].f.x;
    for (i = 3; i >= 0; i--)
        quad.v[i].f.w = 0.0f;
    for (strip_pos = -1.0f; strip_pos <= 1.0f; strip_pos += 0.05f) {
        clipped = 0;
        length_axis.q = 0;
        length_axis.f.z = 1.0f;
        length_axis.f.w = 1.0f;
        matrix_mul_vec3(&length_axis, &length_axis, &g_cuboids_l12[0][vars->transform]);
        axis_length = FastVecLength(&length_axis);
        if (vars->target != -1) {
            gap_behind = 2.3f;
            gap_ahead = 7.0f;
        } else {
            gap_behind = g_barrier_strip_retreat;
            gap_ahead = g_barrier_strip_advance;
        }
        if (vars->hit) {
            if (vars->position - gap_behind / axis_length * 1.5f <= strip_pos) {
                if (vars->position + gap_ahead / axis_length * 0.5f > strip_pos) {
                    if (vars->target == -1)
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
        matrix_mul_vec3(&left_near, &left_near, &g_cuboids_l12[0][vars->transform]);
        matrix_mul_vec3(&left_far, &left_far, &g_cuboids_l12[0][vars->transform]);
        matrix_mul_vec3(&right_near, &right_near, &g_cuboids_l12[0][vars->transform]);
        matrix_mul_vec3(&right_far, &right_far, &g_cuboids_l12[0][vars->transform]);
        transform_vector(&left_near, &left_near, offset_matrix);
        transform_vector(&left_far, &left_far, offset_matrix);
        transform_vector(&right_near, &right_near, offset_matrix);
        transform_vector(&right_far, &right_far, offset_matrix);
        if (clipped) {
            CopyVector(&full_right_near, &right_near);
            if (CollLine(&left_near, &right_near, 2, 0, 0)) {
                CopyVector(&right_near, (V *)g_collision_hit_l12.point.i);
                CopyVector(&right_far, (V *)g_collision_hit_l12.point.i);
            }
        }
        FastVecSub(&to_hero, g_camera_l12.pos, &left_near);
        clipped_length = 0.0f;
        FastVecSub(&across, &right_near, &left_near);
        FastVecCross(&side, &to_hero, &across);
        vec_scale_to_length(&side, &side, 1.0f);
        vec_scale_to_length(quad.v, &side, g_barrier_strip_half_width);
        vec_scale_to_length(&quad.v[1], &side, -g_barrier_strip_half_width);
        vec_scale_to_length(&quad.v[2], &side, g_barrier_strip_half_width);
        vec_scale_to_length(&quad.v[3], &side, -g_barrier_strip_half_width);
        FastVecAdd(quad.v, quad.v, &left_near);
        FastVecAdd(&quad.v[1], &quad.v[1], &left_near);
        FastVecAdd(&quad.v[2], &quad.v[2], &right_near);
        FastVecAdd(&quad.v[3], &quad.v[3], &right_near);
        draw_world_quad(&quad, 0, 1);
        if (clipped) {
            FastVecSub(&span, &quad.v[2], &quad);
            clipped_length = vector_length_sq(&span);
            CopyVector(&right_near, &full_right_near);
            vec_scale_to_length(quad.v, &side, g_barrier_strip_half_width);
            vec_scale_to_length(&quad.v[1], &side, -g_barrier_strip_half_width);
            vec_scale_to_length(&quad.v[2], &side, g_barrier_strip_half_width);
            vec_scale_to_length(&quad.v[3], &side, -g_barrier_strip_half_width);
            FastVecAdd(quad.v, quad.v, &left_near);
            FastVecAdd(&quad.v[1], &quad.v[1], &left_near);
            FastVecAdd(&quad.v[2], &quad.v[2], &right_near);
            FastVecAdd(&quad.v[3], &quad.v[3], &right_near);
        }
        next_phase = phase + phase_step;
        glow_quad = quad;
        lerp_vector(glow_quad.v, quad.v, &quad.v[2], vars->phase);
        lerp_vector(&glow_quad.v[2], quad.v, &quad.v[2], vars->phase + g_barrier_strip_phase_step);
        lerp_vector(&glow_quad.v[1], &quad.v[1], &quad.v[3], vars->phase);
        lerp_vector(&glow_quad.v[3], &quad.v[1], &quad.v[3], vars->phase + g_barrier_strip_phase_step);
        for (j = 3; j >= 0; j--)
            glow_quad.color[j] = g_barrier_next_quad_color;
        phase = next_phase;
        if (next_phase > 0.0f)
            phase = next_phase - 1.0f;
        if (clipped) {
            FastVecSub(&span, &glow_quad, &quad);
            if (clipped_length <= vector_length_sq(&span))
                continue;
        }
        draw_world_quad(&glow_quad, 0, 1);
    }
}
