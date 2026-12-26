#include "include_asm.h"

#include "common.h"
#include "pvars/maktar_nebula_lift.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float FastAddRotations(float, float);
extern float FastSin(float);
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

    *(VecQuad *)object->position = *(VecQuad *)state->start_position;
    *(VecQuad *)object->rot = *(VecQuad *)state->start_rotation;
    step = 0.0003490659f;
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
