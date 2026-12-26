#include "common.h"
#include "vector_math.h"

#include "pvars/homing_pickup.h"
#include "structs/moby.h"

/* glow_l05_ring_init_state_pal, the PAL copy of glow_l05_ring_init_state: four random floats, four fixed ones,
   then the fade table at +0x20 scaled to 50 Hz, which turns its loop into a count-up one. */
void glow_l05_ring_init_state_pal(Moby *obj)
{
    HomingPickupVars *state = obj->pvars;
    float *rand_cursor = state;
    int *fade_table;
    int i;
    int j;

    for (i = 3; i >= 0; i--)
    {
        *rand_cursor = (float)math_random_int_below(255);
        rand_cursor++;
    }

    state->rate[0] = -1.0000000000000000000000e+00f;
    state->rate[1] = -2.2500000000000000000000e+00f;
    state->rate[2] = 1.2500000000000000000000e+00f;
    state->rate[3] = 2.5000000000000000000000e+00f;

    fade_table = (int *)((float *)state + 8);
    for (j = 0; j < 4; j++)
    {
        fade_table[j] = ((s32)(j * 64 + 63) * 5 + 2) / 6;
    }

    state->size[0] = 3.0f;
    state->size[1] = 3.7f;
    state->size[3] = 3.0f;
    state->size[2] = 3.7f;
}
