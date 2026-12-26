#include "common.h"
#include "pvars/space_pickup_d.h"
#include "structs/moby.h"

extern int math_random_int_below(int);

/* func_PAL_L05_0042C798, the PAL copy of func_L05_00426D98: the same C, where the alpha steps take PAL's 50 Hz scale. */
/* Sets up the four glow sprites of an L05 ring: random phases, fixed rates and alpha steps, and sizes (PAL: 50 Hz alpha steps). */
void glow_l05_ring_init_2_pal(Moby *object) {
    SpacePickupDVars *vars = object->pvars;
    float *phase;
    int *alpha;
    int i;
    int j;

    phase = (float *)vars;
    for (i = 3; i >= 0; i--) {
        *phase++ = (float)math_random_int_below(0xFF);
    }
    vars->unk_10 = -1.0f;
    vars->unk_14 = -2.25f;
    vars->unk_18 = 1.25f;
    vars->unk_1C = 2.5f;
    alpha = (int *)((unsigned char *)vars + 0x20);
    for (j = 0; j < 4; j++) {
        alpha[j] = ((0x3F + j * 0x40) * 5 + 2) / 6;
    }
    vars->unk_30 = 2.5f;
    vars->unk_34 = 3.2f;
    vars->unk_38 = 3.2f;
    vars->unk_3C = 2.5f;
}

