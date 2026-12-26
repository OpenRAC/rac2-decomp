#include "common.h"
#include "pvars/timed_effect.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern int g_effect_init_flag __attribute__((sda));

/* func_PAL_L03_0038E5C8, the PAL copy of func_L03_0038B4E8: the same C, with the three
   timers at 0x18, 0x1C and 0x20 scaled to 50 Hz. */
void effect_init_moby_state_pal(Moby *object) {
    TimedEffectVars *state = object->pvars;
    unsigned char *origin = object;
    int value;

    value = state->second_delay;
    state->unk_94 = 0;
    if (value < 0)
        state->second_delay = 0xE;
    value = state->first_delay;
    if (value < 0)
        state->first_delay = 0x10;
    state->unk_BC = 0x80402080;
    state->unk_C0 = 0x80004880;
    state->unk_A4 = 1.0f;
    state->unk_A0 = 0.25f;
    state->unk_A8 = 0;
    state->unk_60 = 0x807F0000;
    state->unk_64 = 0x8000007F;
    state->unk_68 = 0x807F0000;
    state->unk_6C = 0x8000007F;
    origin += 0x10;
    *(VecQuad *)state->origin = *(VecQuad *)origin;
    state->origin[2] = state->origin[2] + 1.1f;
    state->unk_18 = (state->unk_18 * 5 + 2) / 6;
    state->unk_1C = (state->unk_1C * 5 + 2) / 6;
    state->unk_20 = (state->unk_20 * 5 + 2) / 6;
    state->handle = -1;
    state->burst_count = state->burst_count << 3;
    g_effect_init_flag = 0;
}
