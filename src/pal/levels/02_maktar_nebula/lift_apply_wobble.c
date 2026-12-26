#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
typedef int TI128 __attribute__((mode(TI)));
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
    u8 *state = object->pvars;
    float step;
    float next;
    float wave;

    *(TI128 *)object->position = *(TI128 *)(state + 0x90);
    *(TI128 *)object->rot = *(TI128 *)(state + 0xA0);
    step = 0.0003490659f;
    *(float *)(state + 0xB8) = FastAddRotations(*(float *)(state + 0xB8), g_lift_wobble_rot_rate * step);
    wave = FastSin(*(float *)(state + 0xB8));
    next = g_lift_wobble_x_rate * step;
    object->rot[0] += g_lift_wobble_x_scale * wave;
    *(float *)(state + 0xB4) = FastAddRotations(*(float *)(state + 0xB4), next);
    wave = FastSin(*(float *)(state + 0xB4));
    next = g_lift_wobble_y_rate * step;
    object->rot[1] += g_lift_wobble_y_scale * wave;
    *(float *)(state + 0xB0) = FastAddRotations(*(float *)(state + 0xB0), next);
    object->position[2] += g_lift_wobble_height_scale * FastSin(*(float *)(state + 0xB0));
}
