#include "common.h"
#include "pal_frames.h"
#include "pvars/space_pickup_home_and_reward_a.h"
#include "structs/moby.h"
#include "vector_math.h"

/* glow_ring_init_state_3_l05_pal, the PAL copy of glow_ring_init_state_3_l05: the same C, where the alpha steps take PAL's 50 Hz scale. */

/* Sets up the four glow sprites of an L05 ring: random phases, fixed rates and alpha steps, and sizes (PAL: 50 Hz alpha steps). */
void glow_ring_init_state_3_l05_pal(Moby *object) {
    SpacePickupHomeAndRewardAVars *rings = object->pvars;
    float *phase;
    int *alpha;
    int i;
    int j;
    int value;

    phase = (float *)rings;
    for (i = 3; i >= 0; i--) {
        *phase++ = (float)math_random_int_below(0xFF);
    }
    rings->spin_speed[0] = -1.0f;
    rings->spin_speed[1] = -2.25f;
    rings->spin_speed[2] = 1.25f;
    rings->spin_speed[3] = 2.5f;
    alpha = (int *)(rings->unk_20);
    for (j = 0; j < 4; j++) {
        alpha[j] = PAL_FRAMES(0x3F + j * 0x40);
    }
    rings->size[0] = 2.4f;
    rings->size[1] = 3.0f;
    rings->size[3] = 2.4f;
    rings->size[2] = 3.0f;
}
