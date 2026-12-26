#include "common.h"
#include "pvars/combat_actor.h"
#include "structs/moby.h"

extern void mat_build_rotation_from_angles(void *, float *);

/* Advance the four-slot history and capture the attached object position. */
void actor_record_position_history(Moby *actor) {
    CombatActorVars *state = actor->pvars;

    state->unk_4D8 = 0;
    state->unk_4D4 = (state->unk_4D4 + 1) % 4;
    if (state->unk_4D0 < 4)
        (state->unk_4D0)++;
    mat_build_rotation_from_angles((char *)state + (state->unk_4D4 * 16 + 0x3A0), actor->rot);
    if (state->unk_4C4 != 0)
        qcopy((char *)state + state->unk_4D4 * 16 + 0x2A0,
              (char *)(state->unk_4C4 + 0x10));
}
