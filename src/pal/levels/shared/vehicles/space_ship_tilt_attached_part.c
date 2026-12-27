#include "common.h"
#include "pal_frames.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/moby.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/space_ship.h"
#include "structs/vector.h"
extern int g_space_ship_tilt_value __attribute__((sda));
extern float math_approach_target_with_direction_mode(void *, float, float, float, float, void *, int);
extern void func_PAL_002A0F68(void *);

/* Tilts and turns the ship's attached part to follow the ship, easing its roll toward the wanted angle. (PAL: 50 Hz timings) */
void space_ship_tilt_attached_part_pal(Moby *moby) {
    VecQuad direction[1], matrix[3], angles[1], scratch[1], rotation[3], align_dir[1];
    float angle, return_angle;
    SpaceShipVars *vars = moby->pvars;
    float target_angle;
    float accel;
    float rate_b;
    float rate_c;

    if ((unsigned)(vars->child->next_seq - 1) < 3) {
        if (vars->space_ship_tilt == 0)
            vars->brake = 0;
        FastVecSub(direction, g_hero.motion.pos, vars->child->position);
        target_angle = vec_get_heading_angle(vars->child, direction, 0);
        rate_b = vars->move.turn_braking + vars->move.turn_braking;
        accel = vars->move.turn_accel;
        rate_c = vars->move.max_turn_speed;
        angle = 0;
        math_approach_target_with_direction_mode(&angle, target_angle, accel, rate_b, rate_c, &vars->brake, 0);
        qzero_nc(angles);
        ((float *)angles)[2] = *(float *)&vars->brake;
        euler_rotation_basis(matrix, angles);
        multiply_matrix3x3(vars->child->rot_rows[0], vars->child->rot_rows[0], matrix);
        func_PAL_002A0F68(vars->child);
        vars->child->flags |= 0x106;
        refresh_moby_spatial_bounds(vars->child);
        FastVecScale(scratch, vars->ship_up, -1.0f);
        mat_align_to_dir(vars->child->rot_rows[0], scratch, 0);
        vars->space_ship_tilt = PAL_FRAMES(g_space_ship_tilt_value);
        return;
    }
    {
        short return_timer = vars->space_ship_tilt;

        if (return_timer != 0) {
            if (return_timer == PAL_FRAMES(g_space_ship_tilt_value))
                vars->brake = 0;
            *direction = 0;
            ((float *)direction)[0] = 1.0f;
            ((float *)direction)[3] = 1.0f;
            moby_transform_joint_point(moby, 1, matrix);
            qzero_nc(angles);
            matrix_mul_vec3(direction, direction, matrix);
            target_angle = vec_get_heading_angle(vars->child, direction, 0);
            accel = vars->move.turn_accel + vars->move.turn_accel;
            rate_c = vars->move.max_turn_speed;
            rate_b = vars->move.turn_braking * 4.0f;
            return_angle = 0;
            math_approach_target_with_direction_mode(&return_angle, target_angle, accel, rate_b, rate_c, &vars->brake, 0);
            qzero_nc(scratch);
            ((float *)scratch)[2] = *(float *)&vars->brake;
            euler_rotation_basis(rotation, scratch);
            multiply_matrix3x3(vars->child->rot_rows[0], vars->child->rot_rows[0], rotation);
            func_PAL_002A0F68(vars->child);
            vars->child->flags |= 0x106;
            refresh_moby_spatial_bounds(vars->child);
            FastVecScale(align_dir, vars->ship_up, -1.0f);
            mat_align_to_dir(vars->child->rot_rows[0], align_dir, 0);
            FastDecTimer(&vars->space_ship_tilt);
        }
    }
}
