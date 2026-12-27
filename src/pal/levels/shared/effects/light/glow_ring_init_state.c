#include "common.h"
#include "pal_frames.h"
#include "vector_math.h"

#include "pvars/homing_pickup.h"
#include "structs/moby.h"

/* glow_ring_init_state_l05_pal, the PAL copy of glow_ring_init_state_l05: four random floats, four fixed ones,
   then the fade table at +0x20 scaled to 50 Hz, which turns its loop into a count-up one. */
void glow_ring_init_state_l05_pal(Moby *moby)
{
    HomingPickupVars *rings = moby->pvars;
    float *rand_cursor = rings;
    int *fade_table;
    int i;
    int j;

    for (i = 3; i >= 0; i--)
    {
        *rand_cursor = (float)math_random_int_below(255);
        rand_cursor++;
    }

    rings->rate[0] = -1.0f;
    rings->rate[1] = -2.25f;
    rings->rate[2] = 1.25f;
    rings->rate[3] = 2.5f;

    fade_table = (int *)((float *)rings + 8);
    for (j = 0; j < 4; j++)
    {
        fade_table[j] = PAL_FRAMES(j * 64 + 63);
    }

    rings->size[0] = 3.0f;
    rings->size[1] = 3.7f;
    rings->size[3] = 3.0f;
    rings->size[2] = 3.7f;
}
