#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GlowL05RingInitState3Vars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 pad_20[0x10];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
} GlowL05RingInitState3Vars;

extern int math_random_int_below(int);

/* func_PAL_L05_0042BC50, the PAL copy of func_L05_00426270: the same C, where the alpha steps take PAL's 50 Hz scale. */
/* Sets up the four glow sprites of an L05 ring: random phases, fixed rates and alpha steps, and sizes (PAL: 50 Hz alpha steps). */
void glow_l05_ring_init_state_3_pal(Moby *object) {
    GlowL05RingInitState3Vars *vars = object->pvars;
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
    vars->unk_30 = 2.4f;
    vars->unk_34 = 3.0f;
    vars->unk_3C = 2.4f;
    vars->unk_38 = 3.0f;
}

