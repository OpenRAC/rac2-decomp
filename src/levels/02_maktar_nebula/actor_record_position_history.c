#include "common.h"
#include "pvars/combat_actor.h"
#include "structs/moby.h"

extern void mat_build_rotation_from_angles(void *, float *);

/* Advance the four-slot history and capture the attached object position. */
void actor_record_position_history(Moby *actor) {
    CombatActorVars *state = actor->pvars;

    state->unk_4D8 = 0;
    state->trail_slot = (state->trail_slot + 1) % 4;
    if (state->burst_shots < 4)
        (state->burst_shots)++;
    mat_build_rotation_from_angles((char *)state + (state->trail_slot * 16 + 0x3A0), actor->rot);
    if (state->weapon != 0)
        qcopy((char *)state + state->trail_slot * 16 + 0x2A0,
              (char *)(state->weapon + 0x10));
}
