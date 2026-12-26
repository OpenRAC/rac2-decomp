#include "common.h"
#include "pvars/tethered_body.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* 128-bit copies reach lq/sq only through TImode. */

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
    VecQuad pos;
    VecQuad rot;
    VecQuad out;

    qcopy(&pos, moby->position);
    qcopy(&rot, moby->rot);

    switch (moby->state) {
    case 0:
        moby->flags |= MOBY_IS_TARGET;
        state->push.hold_distance = 7.0f;
        state->ride.flags |= 1;
        state->push.use_distance = state->start_yaw;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        pushable_moby_update(moby, &state->push, g_tethered_body_param_a, g_tethered_body_param_b,
                          g_tethered_body_param_c, state->extent);
        break;
    }
    FastVecSub(&out, moby->position, &pos);
    mat_combine_and_store(&state->ride, (char *)&out, (char *)&rot, moby->rot);
}
