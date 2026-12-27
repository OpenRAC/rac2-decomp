#include "common.h"
#include "pal_frames.h"
#include "pvars/space_pickup_home_and_reward_b.h"
#include "structs/moby.h"
#include "vector_math.h"


/* glow_ring_init_state_2_l05_pal, the PAL copy of glow_ring_init_state_2_l05: the same C, where the alpha steps take PAL's 50 Hz scale. */
void glow_ring_init_state_2_l05_pal(Moby *actor) {
    SpacePickupHomeAndRewardBVars *rings = actor->pvars;
    float *rand_cursor;
    int *fade_table;
    int i;
    int j;

    rand_cursor = (float *)rings;
    for (i = 3; i >= 0; i--) {
        *rand_cursor++ = (float)math_random_int_below(0xFF);
    }
    rings->rate[0] = -1.0f;
    rings->rate[1] = -2.25f;
    rings->rate[2] = 1.25f;
    rings->rate[3] = 2.5f;
    fade_table = (int *)(rings->alpha);
    for (j = 0; j < 4; j++) {
        fade_table[j] = PAL_FRAMES(0x3F + j * 0x40);
    }
    rings->size[0] = 2.8f;
    rings->size[1] = 3.5f;
    rings->size[2] = 3.5f;
    rings->size[3] = 2.8f;
}
