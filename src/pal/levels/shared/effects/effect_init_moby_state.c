#include "common.h"
#include "pal_frames.h"
#include "pvars/timed_effect.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern int g_random_vector_frame __attribute__((sda));

/* effect_init_moby_state_pal, the PAL copy of effect_init_moby_state: the same C, with the three
   timers at 0x18, 0x1C and 0x20 scaled to 50 Hz. */
void effect_init_moby_state_pal(Moby *object) {
    TimedEffectVars *state = object->pvars;
    unsigned char *origin = object;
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
    origin += 0x10;
    vec_copy(state->origin, origin);
    state->origin[2] = state->origin[2] + 1.1f;
    state->unk_18 = PAL_FRAMES(state->unk_18);
    state->unk_1C = PAL_FRAMES(state->unk_1C);
    state->unk_20 = PAL_FRAMES(state->unk_20);
    state->handle = -1;
    state->burst_count = state->burst_count << 3;
    g_random_vector_frame = 0;
}
