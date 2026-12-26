#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MaktarNebulaLiftVars {
    /* 0x00 */ u8 pad_00[0xB0];
    /* 0xB0 */ f32 unk_B0;
    /* 0xB4 */ f32 unk_B4;
    /* 0xB8 */ f32 unk_B8;
} MaktarNebulaLiftVars;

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
    MaktarNebulaLiftVars *state = object->pvars;
    float step;
    float next;
    float wave;

    *(TI128 *)object->position = *(TI128 *)((u8 *)state + 0x90);
    *(TI128 *)object->rot = *(TI128 *)((u8 *)state + 0xA0);
    step = 0.0003490659f;
    state->unk_B8 = FastAddRotations(state->unk_B8, g_lift_wobble_rot_rate * step);
    wave = FastSin(state->unk_B8);
    next = g_lift_wobble_x_rate * step;
    object->rot[0] += g_lift_wobble_x_scale * wave;
    state->unk_B4 = FastAddRotations(state->unk_B4, next);
    wave = FastSin(state->unk_B4);
    next = g_lift_wobble_y_rate * step;
    object->rot[1] += g_lift_wobble_y_scale * wave;
    state->unk_B0 = FastAddRotations(state->unk_B0, next);
    object->position[2] += g_lift_wobble_height_scale * FastSin(state->unk_B0);
}
