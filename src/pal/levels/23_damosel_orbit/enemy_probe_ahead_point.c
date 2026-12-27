#include "common.h"
#include "pal_frames.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/collision.h"

#include "pvars/damosel_enemy2.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern int g_child_orientation_timer __attribute__((sda));
extern float math_approach_target_with_direction_mode(void *, float, float, float, float, void *, int);
extern void func_PAL_002A0F68(void *);

extern float g_mothership_surface_radius MACRO_ADDR;
extern int g_enemy_timer_base __attribute__((sda));
extern VecQuad g_coll_line_hit_point_2[];

#define F(i, k) (((float *)&loc[i])[k])

/* enemy_probe_ahead_point_pal, the PAL copy of enemy_probe_ahead_point: the same C, with the follow timer scaled to 50 Hz. */
/* Looks for a point to move to by casting a ray ahead; on a wall hit picks a point away from it and starts a timed dodge. Returns 1 if one was found. (PAL) */
int enemy_probe_ahead_point_pal(Moby *moby) {
    VecQuad loc[8];
    DamoselEnemy2Vars *vars = moby->pvars;
    int value;
    VecQuad *hit_info;
    VecQuad *hit_normal;
    VecQuad *target_ptr;
    VecQuad *clamped_point;

    loc[1] = 0;
    F(1, 2) = vars->move.clearance + vars->move.radius;
    loc[2] = 0;
    F(2, 0) = 4.0f;
    loc[0] = loc[1];
    value = math_random_int_below(8);
    F(2, 1) = (float)value * 0.42857146f + -1.5f;
    F(2, 2) = vars->move.clearance + vars->move.radius;
    loc[1] = loc[2];
    FastVecScale(loc, moby->rot_rows[2], F(0, 2));
    FastVecAdd(loc, loc, moby->position);
    matrix_mul_vec3(&loc[1], &loc[1], moby->rot_rows);
    FastVecAdd(&loc[1], &loc[1], moby->position);
    if (CollLine(loc, &loc[1], 0x12, 0, 0) != 0) {
    hit_info = &g_coll_line_hit_point_2[2];
    hit_normal = &loc[2];
    qcopy(hit_normal, hit_info);
    loc[5] = 0;
    F(5, 0) = 0.0009765625f;
    F(5, 1) = 0.0009765625f;
    F(5, 2) = 0.0009765625f;
    multiply_vectors_xyz(hit_normal, hit_normal, &loc[5]);
    hit_info -= 2;
    vec_scale_to_length(hit_normal, hit_normal, 1.0f);
    FastVecSub(&loc[3], loc, hit_info);
    { float distance = FastVecDot(&loc[3], hit_normal);
    FastVecScale(&loc[4], hit_normal, distance); }
    FastVecSub(&loc[6], &loc[3], &loc[4]);
    vec_scale_to_length(&loc[6], &loc[6], -30.0f);
    target_ptr = (VecQuad *)vars->follow_point;
    FastVecAdd(target_ptr, moby->position, &loc[6]);
    clamped_point = &loc[7];
    FastVecSub(clamped_point, target_ptr, g_hero.motion.gravity_point);
    vec_scale_to_length(clamped_point, clamped_point, g_mothership_surface_radius);
    FastVecAdd(clamped_point, clamped_point, g_hero.motion.gravity_point);
    qcopy(target_ptr, clamped_point);
    value = g_enemy_timer_base;
    vars->has_side = 1;
    vars->timer_26E = PAL_FRAMES(g_enemy_timer_base + math_random_int_range(-value / 2, value / 2));
    vec_scale_to_length(hit_normal, hit_normal, 10.0f);
    FastVecAdd(hit_normal, hit_normal, hit_info);
    return 1;
    }
    return 0;
}

/* Turns the linked child part toward the hero (or toward its joint) with a timed twist and aligns it to the enemy's direction. (PAL) */
void child_update_orientation_pal(Moby *moby) {
    VecQuad base_vec[1], matrix[3], twist_vec[1], scratch_vec[1], matrix2[3], push_vec[1];
    float unused_out0, unused_out1;
    DamoselEnemy2Vars *vars = moby->pvars;
    float angle;
    float rate_a;
    float rate_b;
    float rate_c;

    if (moby->behavior == DAMOSEL_WALKER_FIGHTS || vars->timer_2A6 != 0)
        moby_transform_joint_to_world(moby, 1, vars->target_moby->position);
    else
        moby_copy_joint_transform_to_object(moby, vars->target_moby, 1, 0);
    if (moby->behavior == DAMOSEL_WALKER_FIGHTS) {
        if (vars->timer_2A6 == 0)
            vars->brake = 0;
        FastVecSub(base_vec, g_hero.motion.pos, vars->target_moby->position);
        angle = vec_get_heading_angle(vars->target_moby, base_vec, 0);
        rate_b = vars->move.turn_braking + vars->move.turn_braking;
        rate_a = vars->move.turn_accel;
        rate_c = vars->move.max_turn_speed;
        unused_out0 = 0;
        math_approach_target_with_direction_mode(&unused_out0, angle, rate_a, rate_b, rate_c, &vars->brake, 0);
        qzero_nc(twist_vec);
        ((float *)twist_vec)[2] = *(float *)&vars->brake;
        euler_rotation_basis(matrix, twist_vec);
        multiply_matrix3x3(vars->target_moby->rot_rows[0], vars->target_moby->rot_rows[0], matrix);
        func_PAL_002A0F68(vars->target_moby);
        vars->target_moby->flags |= 0x106;
        refresh_moby_spatial_bounds(vars->target_moby);
        FastVecScale(scratch_vec, vars->up, -1.0f);
        mat_align_to_dir(vars->target_moby->rot_rows[0], scratch_vec, 0);
        vars->timer_2A6 = PAL_FRAMES(g_child_orientation_timer);
        return;
    }
    {
        short timer = vars->timer_2A6;

        if (timer != 0) {
            if (timer == PAL_FRAMES(g_child_orientation_timer))
                vars->brake = 0;
            *base_vec = 0;
            ((float *)base_vec)[0] = 1.0f;
            ((float *)base_vec)[3] = 1.0f;
            moby_transform_joint_point(moby, 1, matrix);
            qzero_nc(twist_vec);
            matrix_mul_vec3(base_vec, base_vec, matrix);
            angle = vec_get_heading_angle(vars->target_moby, base_vec, 0);
            rate_a = vars->move.turn_accel + vars->move.turn_accel;
            rate_c = vars->move.max_turn_speed;
            rate_b = vars->move.turn_braking * 4.0f;
            unused_out1 = 0;
            math_approach_target_with_direction_mode(&unused_out1, angle, rate_a, rate_b, rate_c, &vars->brake, 0);
            qzero_nc(scratch_vec);
            ((float *)scratch_vec)[2] = *(float *)&vars->brake;
            euler_rotation_basis(matrix2, scratch_vec);
            multiply_matrix3x3(vars->target_moby->rot_rows[0], vars->target_moby->rot_rows[0], matrix2);
            func_PAL_002A0F68(vars->target_moby);
            vars->target_moby->flags |= 0x106;
            refresh_moby_spatial_bounds(vars->target_moby);
            FastVecScale(push_vec, vars->up, -1.0f);
            mat_align_to_dir(vars->target_moby->rot_rows[0], push_vec, 0);
            FastDecTimer((short *)&vars->timer_2A6);
        }
    }
}
