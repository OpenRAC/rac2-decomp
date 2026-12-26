#include "common.h"
#include "pal_frames.h"
#include "pvars/mothership.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"


extern int g_shield_fade_state __attribute__((sda));

extern int g_shield_fade_frames __attribute__((sda));

extern float g_shield_fade_time_scale __attribute__((sda));

extern int g_shield_fade_counter;

extern int g_shield_saved_value_a __attribute__((sda));

extern int g_shield_saved_value_b __attribute__((sda));

extern int g_shield_fade_param_a;

extern int g_shield_fade_param_b;


/* mothership_update_shield_fade_pal, the PAL copy of mothership_update_shield_fade: the same C, with the two durations scaled for 50 Hz. */
/* Advances the three-phase transition and updates its state vectors. */
void mothership_update_shield_fade_pal(Moby *shield_moby) {
    MothershipVars *state = shield_moby->pvars;
    float scale;
    float active_fade, inactive_fade, active_duration, inactive_duration;
    union {
        VecQuad q;
        float f[4];
    } axis;

    if ((unsigned char)(shield_moby->state - 8) < 3) {
        scale = 0.0f;
        if (g_shield_fade_state == 0) {
            g_shield_fade_state = 1;
            g_shield_fade_counter = g_shield_fade_frames;
        } else if (g_shield_fade_state != 2) {
            if (state->joint26_part.attached == 0)
                AttachManipulator(shield_moby, 0x26, &state->joint26_part);
            axis.q = 0;
            axis.f[2] = 1.0f;
            axis.f[3] = 1.0f;
            scale = (float)(g_shield_fade_frames - g_shield_fade_counter) * g_shield_fade_time_scale;
            FastVecScale(state->joint26_part.offset.f, (char *)&axis, scale);
            g_shield_fade_counter = g_shield_fade_counter - 1;
            if (g_shield_fade_counter == -1)
                g_shield_fade_state = 2;
        } else {
            g_shield_fade_counter = g_shield_fade_frames;
            if (state->joint26_part.attached == 0)
                AttachManipulator(shield_moby, 0x26, &state->joint26_part);
            axis.q = 0;
            axis.f[2] = 1.0f;
            axis.f[3] = 1.0f;
            scale = (float)g_shield_fade_frames * g_shield_fade_time_scale;
            FastVecScale(state->joint26_part.offset.f, (char *)&axis, scale);
            if (state->joint27_part.attached == 0)
                AttachManipulator(shield_moby, 0x27, &state->joint27_part);
            state->body_turn = 1.4726216f;
            build_axis_rotation_quaternion(state->joint27_part.quat.f, 1, 1.4726216f);
        }
        qzero_nc(state->joint26_part.quat.f);
        active_duration = g_shield_fade_time_scale * (float)g_shield_fade_frames * 4.0f;
        state->joint26_part.absolute = 1;
        state->joint26_part.blend = 1.0f;
        state->joint26_part.quat.f[3] = 1.0f;
        state->joint26_part.scale.f[3] = 1.0f;
        active_fade = 1.0f - scale / active_duration;
        state->joint26_part.scale.f[2] = active_fade;
        state->joint26_part.scale.f[1] = active_fade;
        state->joint26_part.scale.f[0] = active_fade;
    } else if (g_shield_fade_state != 0) {
        if (state->joint26_part.attached == 0)
            AttachManipulator(shield_moby, 0x26, &state->joint26_part);
        axis.q = 0;
        axis.f[2] = 1.0f;
        axis.f[3] = 1.0f;
        scale = (float)g_shield_fade_counter * g_shield_fade_time_scale;
        FastVecScale(state->joint26_part.offset.f, (char *)&axis, scale);
        g_shield_fade_counter = g_shield_fade_counter - 1;
        if (g_shield_fade_counter == -1) {
            g_shield_fade_state = 0;
            g_shield_fade_param_a = PAL_FRAMES(g_shield_saved_value_a);
            g_shield_fade_param_b = PAL_FRAMES(g_shield_saved_value_b);
        }
        qzero_nc(state->joint26_part.quat.f);
        inactive_duration = g_shield_fade_time_scale * (float)g_shield_fade_frames;
        state->joint26_part.absolute = 1;
        state->joint26_part.blend = 1.0f;
        state->joint26_part.quat.f[3] = 1.0f;
        state->joint26_part.scale.f[3] = 1.0f;
        inactive_fade = 1.0f - scale / (inactive_duration * 2.0f);
        state->joint26_part.scale.f[2] = inactive_fade;
        state->joint26_part.scale.f[1] = inactive_fade;
        state->joint26_part.scale.f[0] = inactive_fade;
    }
}
