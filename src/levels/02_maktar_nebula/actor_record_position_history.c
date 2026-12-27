#include "common.h"
#include "pvars/combat_actor.h"
#include "structs/moby.h"
#include "game/math.h"


/* Advance the four-slot history and capture the attached object position. */
void actor_record_position_history(Moby *actor) {
    CombatActorVars *state = actor->pvars;

    state->unk_4D8 = 0;
    state->trail_index = (state->trail_index + 1) % 4;
    if (state->trail_count < 4)
        state->trail_count++;
    mat_build_rotation_from_angles(state->trail_rotations[state->trail_index], actor->rot);
    if (state->parts[1] != 0)
        qcopy(state->trail_points[state->trail_index], state->parts[1]->position);
}
