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

    *(VecQuad *)object->position = *(VecQuad *)state->unk_090;
    *(VecQuad *)object->rot = *(VecQuad *)state->unk_0A0;
    step = 0.0003490659f;
    state->unk_0B8 = FastAddRotations(state->unk_0B8, g_lift_wobble_rot_rate * step);
    wave = FastSin(state->unk_0B8);
    next = g_lift_wobble_x_rate * step;
    object->rot[0] += g_lift_wobble_x_scale * wave;
    state->unk_0B4 = FastAddRotations(state->unk_0B4, next);
    wave = FastSin(state->unk_0B4);
    next = g_lift_wobble_y_rate * step;
    object->rot[1] += g_lift_wobble_y_scale * wave;
    state->unk_0B0 = FastAddRotations(state->unk_0B0, next);
    object->position[2] += g_lift_wobble_height_scale * FastSin(state->unk_0B0);
}
