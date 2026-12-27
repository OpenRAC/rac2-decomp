#include "common.h"

#include "pvars/wave_line.h"
#include "structs/moby.h"

/* Clear both entry tables and reset the record state. */
void wave_line_reset_effect_pal(Moby *object)
{
    WaveLineVars *state = object->pvars;
    int i;

    for (i = 0; i < 10; i++) {
        state->line_points[i].f[0] = 0;
        state->line_points[i].f[1] = 0;
        state->line_points[i].f[2] = 0;
        state->line_points[i].f[3] = 1.0f;
    }

    for (i = 0; i < 20; i++) {
        state->wave_points[i].f[0] = 0;
        state->wave_points[i].f[1] = 0;
        state->wave_points[i].f[2] = 0;
        state->wave_points[i].f[3] = 1.0f;
    }

    state->phase2 = 0;
    state->timer = 5;
    state->phase3 = 0;
    state->unk_14 = 0;
    state->phase1 = 0;
}
