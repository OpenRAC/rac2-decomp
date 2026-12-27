#include "common.h"

#include "pvars/wave_line.h"
#include "structs/moby.h"

/* Clear both entry tables and reset the record state. */
void wave_line_reset_effect_pal(Moby *object)
{
    WaveLineVars *state = object->pvars;
    int i;

    for (i = 0; i < 10; i++) {
        *(int *)((state->point_buffer) + i * 16) = 0;
        *(int *)((state->point_buffer) + i * 16 + 4) = 0;
        *(int *)((state->point_buffer) + i * 16 + 8) = 0;
        *(float *)((state->point_buffer) + i * 16 + 12) = 1.0f;
    }

    for (i = 0; i < 20; i++) {
        *(int *)((state->state_buffer) + i * 16) = 0;
        *(int *)((state->state_buffer) + i * 16 + 4) = 0;
        *(int *)((state->state_buffer) + i * 16 + 8) = 0;
        *(float *)((state->state_buffer) + i * 16 + 12) = 1.0f;
    }

    state->phase2 = 0;
    state->unk_1C = 5;
    state->phase3 = 0;
    state->unk_14 = 0;
    state->phase1 = 0;
}
