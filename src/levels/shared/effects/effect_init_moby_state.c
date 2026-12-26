#include "common.h"
#include "pvars/timed_effect.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern int g_effect_init_flag __attribute__((sda));

/* Sets the starting values (colors, sizes, timers and position) of an effect moby when it is created. */
void effect_init_moby_state(Moby *object) {
    TimedEffectVars *state = object->pvars;
    unsigned char *source = object;
    int value;

    value = state->second_delay;
    state->phase_a = 0;
    if (value < 0)
        state->second_delay = 0xE;
    value = state->first_delay;
    if (value < 0)
        state->first_delay = 0x10;
    state->unk_BC = 0x80402080;
    state->unk_C0 = 0x80004880;
    state->sway_scale = 1.0f;
    state->amplitude = 0.25f;
    state->phase_b = 0;
    state->unk_60 = 0x807F0000;
    state->unk_64 = 0x8000007F;
    state->unk_68 = 0x807F0000;
    state->unk_6C = 0x8000007F;
    source += 0x10;
    *(VecQuad *)state->origin = *(VecQuad *)source;
    state->handle = -1;
    state->burst_count = state->burst_count << 3;
    state->origin[2] = state->origin[2] + 1.1f;
    g_effect_init_flag = 0;
}
