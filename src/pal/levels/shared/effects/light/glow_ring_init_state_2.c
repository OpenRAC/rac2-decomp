#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GlowL05RingInitState2Vars {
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
} GlowL05RingInitState2Vars;

extern int math_random_int_below(int);

/* func_PAL_L05_004224E8, the PAL copy of func_L05_0041D728: the same C, where the alpha steps take PAL's 50 Hz scale. */
void glow_l05_ring_init_state_2_pal(Moby *actor) {
    GlowL05RingInitState2Vars *state = actor->pvars;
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


