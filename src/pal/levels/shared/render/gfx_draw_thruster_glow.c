#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GfxDraw18Vars {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ u8 pad_3C[0x1C];
    /* 0x58 */ s32 texture;
    /* 0x5C */ u8 pad_5C[0x4];
    /* 0x60 */ f32 angle_60;
    /* 0x64 */ f32 angle_64;
    /* 0x68 */ f32 angle_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ u8 pad_70[0x30];
    /* 0xA0 */ s32 timer;
} GfxDraw18Vars;

typedef int TI128 __attribute__((mode(TI)));
extern short g_thruster_glow_enabled;
extern void FastVecAdd(char *, char *, char *);
extern void vec_scale_to_length(char *, char *, float);
extern int fast_dec_word_timer(char *);
extern float FastAddRotations(float, float);
extern void gfx_l04_draw_billboard_sprite(char *, int, int, int, float, float, float, float);

/* Spins the thruster glow angles and draws three billboard sprites in front of the object, colored by whether the glow is on. */
void gfx_draw_thruster_glow_pal(Moby *object)
{
    GfxDraw18Vars *state = object->pvars;
    TI128 v;
    char *up_axis;
    int color_a;
    int color_b;

    state->angle_60 = FastAddRotations(state->angle_60, 0.01f);
    state->angle_64 = FastAddRotations(state->angle_64, -0.007f);
    state->angle_68 = FastAddRotations(state->angle_68, 0.007f);
    state->unk_6C = FastAddRotations(state->unk_6C, state->unk_38 * 0.02f);
    up_axis = object->rot_rows[2];
    qcopy(&v, up_axis);
    color_a = 0;
    vec_scale_to_length((char *)&v, (char *)&v, 0.05f);
    color_b = 0;
    FastVecAdd((char *)&v, object->position, (char *)&v);
    if (g_thruster_glow_enabled != 0) {
        state->timer = 6;
    } else {
        color_a = 0x0FC85A5A;
        color_b = 0x28FF3232;
    }
    if (fast_dec_word_timer(&state->timer) == 0) {
        int k = state->timer * 5;
        int lo = (0x6E - k) | 0x1E000000;

        color_a = ((k + 0x6E) << 16) | lo;
        color_b = ((k + 0x96) << 16) | lo;
    }
    gfx_l04_draw_billboard_sprite((char *)&v, state->texture, color_a, 1, 0.27f, 0.35f, state->angle_60, 0.0f);
    gfx_l04_draw_billboard_sprite((char *)&v, state->texture, color_a, 1, 0.27f, 0.35f, state->angle_64, 0.0f);
    gfx_l04_draw_billboard_sprite((char *)&v, 0x36, color_b, 1, 0.22f, 0.35f, state->angle_68, 0.0f);
}



/* func_L05_00419F10 is defined in L05_00419F10-g8.c. */

/* Does nothing. */
void stub_l05_empty_pal(void)
{
    char buf[0x20];
}

