#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "vector_math.h"

#include "pvars/moby4070.h"
#include "structs/moby.h"

/* Moves the object using its stored speed, pulls it down when it is high, and slows it after a bump (PAL: 50 Hz timings). */
void actor_apply_fall_move_pal(Moby *moby, Moby4070Vars *vars, float accel, float decel, float max_speed)
{
    char position[16];
    Moby4070Vars *vars_copy = vars;

    if (*(float *)vars->ceiling - 0.3f < moby->position[2]) {
        vars->drift[2] -= PAL_SPEED(PER_SEC(9.8f));
    }
    qcopy(position, moby->position);
    math_step_value_toward_target(position + 8, &vars_copy->drift[2], vars_copy->hover_z, accel, decel, max_speed);
    if (math_blend_scaled_count(moby, vars_copy->drift, 0x400, 0x10, 1.0f, 0.0f) != 0) {
        FastVecScale(vars_copy->drift, vars_copy->drift, 0.5f);
    }
}
