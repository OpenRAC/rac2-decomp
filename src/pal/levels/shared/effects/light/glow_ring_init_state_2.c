#include "common.h"
#include "pvars/space_pickup_home_and_reward_b.h"
#include "structs/moby.h"

extern int math_random_int_below(int);

/* func_PAL_L05_004224E8, the PAL copy of func_L05_0041D728: the same C, where the alpha steps take PAL's 50 Hz scale. */
void glow_l05_ring_init_state_2_pal(Moby *actor) {
    SpacePickupHomeAndRewardBVars *state = actor->pvars;
    float *rand_cursor;
    int *fade_table;
    int i;
    int j;

    rand_cursor = (float *)state;
    for (i = 3; i >= 0; i--) {
        *rand_cursor++ = (float)math_random_int_below(0xFF);
    }
    state->unk_10 = -1.0f;
    state->unk_14 = -2.25f;
    state->unk_18 = 1.25f;
    state->unk_1C = 2.5f;
    fade_table = (int *)((unsigned char *)state + 0x20);
    for (j = 0; j < 4; j++) {
        fade_table[j] = ((0x3F + j * 0x40) * 5 + 2) / 6;
    }
    state->unk_30 = 2.8f;
    state->unk_34 = 3.5f;
    state->unk_38 = 3.5f;
    state->unk_3C = 2.8f;
}

