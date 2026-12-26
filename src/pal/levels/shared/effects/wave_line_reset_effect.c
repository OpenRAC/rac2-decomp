#include "include_asm.h"

#include "common.h"
#include "pvars/wave_line.h"
#include "structs/moby.h"

/* Clear both entry tables and reset the record state. */
void wave_line_reset_effect_pal(Moby *object)
{
    WaveLineVars *state = object->pvars;
    int i;

    for (i = 0; i < 10; i++) {
        *(int *)(((char *)state->point_buffer) + i * 16 + 0) = 0;
        *(int *)(((char *)state->point_buffer) + i * 16 + 4) = 0;
        *(int *)(((char *)state->point_buffer) + i * 16 + 8) = 0;
        *(float *)(((char *)state->point_buffer) + i * 16 + 12) = 1.0f;
    }

    for (i = 0; i < 20; i++) {
        *(int *)(((char *)state->state_buffer) + i * 16 + 0) = 0;
        *(int *)(((char *)state->state_buffer) + i * 16 + 4) = 0;
        *(int *)(((char *)state->state_buffer) + i * 16 + 8) = 0;
        *(float *)(((char *)state->state_buffer) + i * 16 + 12) = 1.0f;
    }

    state->unk_0C = 0;
    state->unk_1C = 5;
    state->unk_10 = 0;
    state->unk_14 = 0;
    state->unk_08 = 0;
}

