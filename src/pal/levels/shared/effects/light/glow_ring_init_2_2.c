#include "common.h"
#include "pal_frames.h"
#include "pvars/space_pickup_d.h"
#include "structs/moby.h"
#include "vector_math.h"


/* glow_ring_init_2_l05_pal, the PAL copy of glow_ring_init_2_l05: the same C, where the alpha steps take PAL's 50 Hz scale. */
/* Sets up the four glow sprites of an L05 ring: random phases, fixed rates and alpha steps, and sizes (PAL: 50 Hz alpha steps). */
void glow_ring_init_2_l05_pal(Moby *object) {
    SpacePickupDVars *rings = object->pvars;
    float *phase;
    int *alpha;
    int i;
    int j;

    phase = (float *)rings;
    for (i = 3; i >= 0; i--) {
        *phase++ = (float)math_random_int_below(0xFF);
    }
    rings->rate[0] = -1.0f;
    rings->rate[1] = -2.25f;
    rings->rate[2] = 1.25f;
    rings->rate[3] = 2.5f;
    alpha = (int *)(rings->alpha);
    for (j = 0; j < 4; j++) {
        alpha[j] = PAL_FRAMES(0x3F + j * 0x40);
    }
    rings->size[0] = 2.5f;
    rings->size[1] = 3.2f;
    rings->size[2] = 3.2f;
    rings->size[3] = 2.5f;
}
