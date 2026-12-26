#include "common.h"
#include "pal_frames.h"
#include "pvars/space_pickup_home_and_reward_b.h"
#include "structs/moby.h"
#include "vector_math.h"


/* glow_l05_ring_init_state_2_pal, the PAL copy of glow_l05_ring_init_state_2: the same C, where the alpha steps take PAL's 50 Hz scale. */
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
    state->rate[0] = -1.0f;
    state->rate[1] = -2.25f;
    state->rate[2] = 1.25f;
    state->rate[3] = 2.5f;
    fade_table = (int *)((unsigned char *)state + 0x20);
    for (j = 0; j < 4; j++) {
        fade_table[j] = PAL_FRAMES(0x3F + j * 0x40);
    }
    state->size[0] = 2.8f;
    state->size[1] = 3.5f;
    state->size[2] = 3.5f;
    state->size[3] = 2.8f;
}
