#include "common.h"
#include "structs/moby.h"
#include "pvars/mothership.h"

typedef int TI128 __attribute__((mode(TI)));

extern int g_shield_fade_state __attribute__((sda));

extern int g_shield_fade_frames __attribute__((sda));

extern float g_shield_fade_time_scale __attribute__((sda));

extern int g_shield_fade_counter;

extern int g_shield_saved_value_a __attribute__((sda));

extern int g_shield_saved_value_b __attribute__((sda));

extern int g_shield_fade_param_a;

extern int g_shield_fade_param_b;

extern void AttachManipulator(char *, int, char *);

extern void FastVecScale(char *, char *, float);

extern void build_axis_rotation_quaternion(void *, int, float);

/* Advances the three-phase transition and updates its state vectors. */
void mothership_update_shield_fade(Moby *obj) {
    MothershipVars *state = obj->pvars;
    float scale;
    float active_fade, inactive_fade, active_duration, inactive_duration;
    union {
        TI128 q;
        float f[4];
    } vec;

    if ((unsigned char)(obj->state - 8) < 3) {
        scale = 0.0f;
        if (g_shield_fade_state == 0) {
            g_shield_fade_state = 1;
            g_shield_fade_counter = g_shield_fade_frames;
        } else if (g_shield_fade_state != 2) {
            if (state->unk_471 == 0)
                AttachManipulator(obj, 0x26, (char *)state + 0x470);
            vec.q = 0;
            vec.f[2] = 1.0f;
            vec.f[3] = 1.0f;
            scale = (float)(g_shield_fade_frames - g_shield_fade_counter) * g_shield_fade_time_scale;
            FastVecScale(state->unk_4A0, (char *)&vec, scale);
            g_shield_fade_counter = g_shield_fade_counter - 1;
            if (g_shield_fade_counter == -1)
                g_shield_fade_state = 2;
        } else {
            g_shield_fade_counter = g_shield_fade_frames;
            if (state->unk_471 == 0)
                AttachManipulator(obj, 0x26, (char *)state + 0x470);
            vec.q = 0;
            vec.f[2] = 1.0f;
            vec.f[3] = 1.0f;
            scale = (float)g_shield_fade_frames * g_shield_fade_time_scale;
            FastVecScale(state->unk_4A0, (char *)&vec, scale);
            if (state->unk_4B1 == 0)
                AttachManipulator(obj, 0x27, (char *)state + 0x4B0);
            state->unk_578 = 1.4726216f;
            build_axis_rotation_quaternion((char *)state + 0x4C0, 1, 1.4726216f);
        }
        qzero_nc((char *)state + 0x480);
        active_duration = g_shield_fade_time_scale * (float)g_shield_fade_frames * 4.0f;
        state->unk_473 = 1;
        state->unk_47C = 1.0f;
        state->unk_48C = 1.0f;
        state->unk_49C = 1.0f;
        active_fade = 1.0f - scale / active_duration;
        state->active_fade_498 = active_fade;
        state->active_fade_494 = active_fade;
        state->active_fade_490 = active_fade;
    } else if (g_shield_fade_state != 0) {
        if (state->unk_471 == 0)
            AttachManipulator(obj, 0x26, (char *)state + 0x470);
        vec.q = 0;
        vec.f[2] = 1.0f;
        vec.f[3] = 1.0f;
        scale = (float)g_shield_fade_counter * g_shield_fade_time_scale;
        FastVecScale(state->unk_4A0, (char *)&vec, scale);
        g_shield_fade_counter = g_shield_fade_counter - 1;
        if (g_shield_fade_counter == -1) {
            g_shield_fade_param_a = g_shield_saved_value_a;
            g_shield_fade_param_b = g_shield_saved_value_b;
            g_shield_fade_state = 0;
        }
        qzero_nc((char *)state + 0x480);
        inactive_duration = g_shield_fade_time_scale * (float)g_shield_fade_frames;
        state->unk_473 = 1;
        state->unk_47C = 1.0f;
        state->unk_48C = 1.0f;
        state->unk_49C = 1.0f;
        inactive_fade = 1.0f - scale / (inactive_duration * 2.0f);
        state->active_fade_498 = inactive_fade;
        state->active_fade_494 = inactive_fade;
        state->active_fade_490 = inactive_fade;
    }
}
