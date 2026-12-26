#include "include_asm.h"



#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DebrisPiece2Vars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 angles[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ s16 timer;
    /* 0x32 */ u16 unk_32;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ f32 unk_38;
} DebrisPiece2Vars;

extern void FastVecSub(void *, void *, void *);
extern int FloatToInt(float);
extern void gfx_add_draw_callback_third(void (*)(void *), void *);
extern void FastVecSub(void *, void *, void *);
extern int FastDecTimer(void *);
extern void gfx_add_draw_callback_third(void (*)(void *), void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern void reflect_vector(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern float FastVecLength(void *);
extern int FloatToInt(float);
extern void euler_rotation_basis(void *, void *);
extern void part_l00_spawn_explosion_burst_pal(void *, void *, float, float, int);
extern char *SpawnExplosion_pal(void *, float, float, int, int, int, int, int, int, int, int, int, int, int);
extern void DeleteMoby(void *);
extern int coll_test_point(void *, int, float, void *);
extern void math_build_axis_angle_quat(void *, void *, float);
extern void quaternion_to_matrix(void *, void *);
extern void mat_get_euler_angles(void *, void *);
extern float g_scratch_direction_quad[];
extern void racer_draw_trail_pal(void *);
extern void FastVecAdd(void *, void *, void *);

/* Updates a debris piece: counts down its life, spins and falls, bounces off surfaces, then explodes or fades out and removes itself (PAL: 50 Hz timings). */
void debris_l04_piece_update_pal(Moby *moby)
{
    float old_point[4];
    float rot[12];
    float point[4];
    float delta[4];
    float probe[4];
    float matrix[13];
    float bounce[4];
    float axis[4];
    DebrisPiece2Vars *vars = moby->pvars;
    float speed, dot;
    float radius;
    vars->unk_32 += 1;
    switch (moby->state) {
    case 1:
        if (FastDecTimer(&vars->timer)) {
            moby->state = (vars->unk_34 & 1) ? 3 : 2;
            vars->timer = FloatToInt(8.666667f);
            return;
        }
        if (vars->unk_34 & 4) gfx_add_draw_callback_third(racer_draw_trail_pal, moby);
        break;
    case 2:
        matrix_mul_vec3(old_point, vars->unk_20, moby->rot_rows);
        FastVecAdd(old_point, old_point, moby->position);
        if (vars->unk_34 & 2) part_l00_spawn_explosion_burst_pal(moby, old_point, 0.3f, 10.0f, -1);
        else SpawnExplosion_pal(moby->position, 0.5f, 0.0f, 0, 25, 20, 20, 20, 45, 0, 0, 0, 0, 0);
        goto destroy;
    case 3:
        if (FastDecTimer(&vars->timer)) {
        case 0:
        destroy:
            DeleteMoby(moby);
            return;
        }
        moby->alpha = FloatToInt((float)vars->timer * 14.76923f);
        break;
    }
    euler_rotation_basis(rot, vars->angles);
    matrix_mul_vec3(old_point, vars->unk_20, moby->rot_rows);
    multiply_matrix3x3(moby->rot_rows, rot, moby->rot_rows);
    matrix_mul_vec3(point, vars->unk_20, moby->rot_rows);
    FastVecSub(delta, point, old_point);
    FastVecSub(moby->position, moby->position, delta);
    FastVecAdd(moby->position, moby->position, vars);
    vars->unk_08 -= vars->unk_38;
    radius = vars->unk_20[3];
    matrix_mul_vec3(probe, vars->unk_20, moby->rot_rows);
    FastVecAdd(probe, probe, moby->position);
    if (coll_test_point(probe, 0, radius, moby)) {
        vec_scale_to_length(g_scratch_direction_quad, g_scratch_direction_quad, 1.0f);
        speed = FastVecLength(vars);
        dot = FastVecDot(vars, g_scratch_direction_quad);
        if (dot < 0.0f) {
            reflect_vector(vars, vars, g_scratch_direction_quad);
            vec_scale_to_length(bounce, g_scratch_direction_quad, dot * 0.5f);
            FastVecAdd(vars, vars, bounce);
            vec_scale_to_length(vars, vars, speed);
            FastVecCross(axis, g_scratch_direction_quad, vars);
            vec_scale_to_length(axis, axis, 1.0f);
            math_build_axis_angle_quat(axis, axis, FastVecLength(vars->angles));
            quaternion_to_matrix(axis, matrix);
            mat_get_euler_angles(matrix, vars->angles);
            if ((short)vars->unk_32 >= 13) vars->timer = 0;
        }
    }
}

