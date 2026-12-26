#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TetheredBodyVars {
    /* 0x00 */ u8 pad_00[0x84];
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ u8 pad_8C[0x50];
    /* 0xDC */ s32 unk_DC;
    /* 0xE0 */ s32 extent;
    /* 0xE4 */ f32 unk_E4;
} TetheredBodyVars;

/* 128-bit copies reach lq/sq only through TImode. */
typedef int TI128 __attribute__((mode(TI)));

/* 0x1AEFF0 + 0x2E18 : the three floats the retail reads through $gp here. */
extern float g_tethered_body_param_a __attribute__((sda));

extern float g_tethered_body_param_b __attribute__((sda));

extern float g_tethered_body_param_c __attribute__((sda));

extern void FastVecSub(void *, void *, void *);

extern void moby_set_state(char *, int, int);

extern void mat_combine_and_store(char *, char *, char *, char *);

/* func_L01_0031AB20 takes two pointers, an int ($a2) and three floats ($f12-$f14).
   The floats-then-int spelling follows the level 12 callers; the shared L01 caller
   spells it int-first, and the EE ABI makes the two equivalent. */
extern void pushable_moby_update(void *, void *, f32, f32, f32, s32);

/* The three floats of case 1 are read through $gp, and the two 128-bit copies are
   qcopy (retail materialises both addresses: addiu; lq 0; sq 0). */
/* Updates moby class 3976: sets itself up, then keeps moving as a tethered body and drags its attached part along by the distance it moved. */
void tethered_body_update(Moby *moby) {
    TetheredBodyVars *state = moby->pvars;
    TI128 pos;
    TI128 rot;
    TI128 out;

    qcopy(&pos, moby->position);
    qcopy(&rot, moby->rot);

    switch (moby->state) {
    case 0:
        moby->flags |= MOBY_IS_TARGET;
        state->unk_84 = 7.0f;
        state->unk_DC |= 1;
        state->unk_88 = state->unk_E4;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        pushable_moby_update(moby, (char *)state + 0x50, g_tethered_body_param_a, g_tethered_body_param_b,
                          g_tethered_body_param_c, state->extent);
        break;
    }
    FastVecSub(&out, moby->position, &pos);
    mat_combine_and_store((char *)state + 0xA0, (char *)&out, (char *)&rot, moby->rot);
}
