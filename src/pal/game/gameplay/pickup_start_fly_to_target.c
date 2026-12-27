#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float math_random_float_range(float a, float b);
extern void vec_scale_to_length(char *a, char *b, float f);
extern void math_build_axis_angle_quat(char *a, char *b, float f);

/* Starts a pickup flying toward a target object, with a random sideways and upward kick. */
int pickup_start_fly_to_target_pal(Moby *moby, char *target, float side_angle, float lift_angle)
{
    Vec4f axis, to_target, m2;
    char *vars;
    char *velocity;

    vars = moby->pvars;
    if (moby->state == 4)
        return 0;
    if (side_angle == 0.0f)
        side_angle = math_random_float_range(-30.0f, 30.0f) * DEG(1);
    if (lift_angle == 0.0f)
        lift_angle = math_random_float_range(0.0f, 30.0f) * DEG(1);
    velocity = vars + 32;
    if (moby->state == 3) {
        euler_rotation_basis((char *)&axis, vars + 16);
        vec_scale_to_length(velocity, (char *)&m2, PAL_SPEED(PER_SEC(8)));
    }
    *(float *)(vars + 0x64) = 0.0f;
    *(float *)(vars + 0x4C) = side_angle;
    *(float *)(vars + 0x48) = lift_angle;
    *(char **)(vars + 0x60) = target;
    FastVecSub((char *)&to_target, target + 16, moby->position);
    vars = vars + 48;
    FastVecCross((char *)&axis, velocity, (char *)&to_target);
    vec_scale_to_length(vars, (char *)&axis, 1.0f);
    math_build_axis_angle_quat(vars, vars, PAL_SPEED(PER_SEC(DEG(720))));
    moby->state = 4;
    return 1;
}
