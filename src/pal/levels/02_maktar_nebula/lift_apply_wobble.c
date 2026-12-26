#include "common.h"
#include "pal_units.h"
#include "vector_math.h"

#include "pvars/maktar_nebula_lift.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float g_lift_wobble_rot_rate __attribute__((sda));
extern float g_lift_wobble_x_scale __attribute__((sda));
extern float g_lift_wobble_x_rate __attribute__((sda));
extern float g_lift_wobble_y_scale __attribute__((sda));
extern float g_lift_wobble_y_rate __attribute__((sda));
extern float g_lift_wobble_height_scale __attribute__((sda));

/* Restore the base pose, then advance its three independent oscillations. */
void lift_apply_wobble_pal(Moby *object)
{
    MaktarNebulaLiftVars *state = object->pvars;
    float step;
    float next;
    float wave;

    vec_copy(object->position, state->start_position);
    vec_copy(object->rot, state->start_rotation);
    step = PAL_SPEED(DEG_PER_SEC(1));
    state->sway_phase_rot = FastAddRotations(state->sway_phase_rot, g_lift_wobble_rot_rate * step);
    wave = FastSin(state->sway_phase_rot);
    next = g_lift_wobble_x_rate * step;
    object->rot[0] += g_lift_wobble_x_scale * wave;
    state->sway_phase_y = FastAddRotations(state->sway_phase_y, next);
    wave = FastSin(state->sway_phase_y);
    next = g_lift_wobble_y_rate * step;
    object->rot[1] += g_lift_wobble_y_scale * wave;
    state->sway_phase_x = FastAddRotations(state->sway_phase_x, next);
    object->position[2] += g_lift_wobble_height_scale * FastSin(state->sway_phase_x);
}
