#include "common.h"
#include "pvars/timed_effect.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern int g_random_vector_frame __attribute__((sda));

/* Sets the starting values (colors, sizes, timers and position) of an effect moby when it is created. */
void effect_init_moby_state(Moby *object) {
    TimedEffectVars *state = object->pvars;
    unsigned char *source = object;
    int value;

    value = state->core_texture;
    state->phase_a = 0;
    if (value < 0)
        state->core_texture = 0xE;
    value = state->glow_texture;
    if (value < 0)
        state->glow_texture = 0x10;
    state->unk_BC = 0x80402080;
    state->unk_C0 = 0x80004880;
    state->sway_scale = 1.0f;
    state->amplitude = 0.25f;
    state->phase_b = 0;
    state->pulse_look.core_color = 0x807F0000;
    state->pulse_look.glow_color = 0x8000007F;
    state->pulse_look.sway_core_color = 0x807F0000;
    state->pulse_look.sway_glow_color = 0x8000007F;
    source += 0x10;
    vec_copy(state->origin, source);
    state->handle = -1;
    state->first_ribbon = state->first_ribbon << 3;
    state->origin[2] = state->origin[2] + 1.1f;
    g_random_vector_frame = 0;
}
