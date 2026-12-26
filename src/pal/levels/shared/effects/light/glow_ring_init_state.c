#include "include_asm.h"


#include "common.h"
#include "pvars/homing_pickup.h"
#include "structs/moby.h"

extern int math_random_int_below(int x);

/* func_PAL_L05_004211C0, the PAL copy of func_L05_0041C410: four random floats, four fixed ones,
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

    state->unk_10 = -1.0000000000000000000000e+00f;
    state->unk_14 = -2.2500000000000000000000e+00f;
    state->unk_18 = 1.2500000000000000000000e+00f;
    state->unk_1C = 2.5000000000000000000000e+00f;

    fade_table = (int *)((float *)state + 8);
    for (j = 0; j < 4; j++)
    {
        fade_table[j] = ((s32)(j * 64 + 63) * 5 + 2) / 6;
    }

    state->unk_30 = 3.0f;
    state->unk_34 = 3.7f;
    state->unk_3C = 3.0f;
    state->unk_38 = 3.7f;
}

