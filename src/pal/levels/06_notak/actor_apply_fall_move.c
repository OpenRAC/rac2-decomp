#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "vector_math.h"

#include "pvars/moby4070.h"
#include "structs/moby.h"

/* Moves the object using its stored speed, pulls it down when it is high, and slows it after a bump (PAL: 50 Hz timings). */
void actor_apply_fall_move_pal(Moby *moby, Moby4070Vars *vars, float f, float g, float h)
{
    char position[16];
    Moby4070Vars *q = vars;

    if (*(float *)vars->ceiling - 0.3f < moby->position[2]) {
        vars->drift[2] -= PAL_SPEED(PER_SEC(9.8f));
    }
    qcopy(position, moby->position);
    math_step_value_toward_target(position + 8, &q->drift[2], q->hover_z, f, g, h);
    if (math_blend_scaled_count(moby, q->drift, 0x400, 0x10, 1.0f, 0.0f) != 0) {
        FastVecScale(q->drift, q->drift, 0.5f);
    }
}
