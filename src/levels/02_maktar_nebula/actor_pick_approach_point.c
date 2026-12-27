#include "common.h"
#include "units.h"
#include "pvars/combat_actor.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"

/* Picks a random spot near the target for the actor to walk to, about 8 units away. */
void actor_pick_approach_point(Moby *actor, float *target_pos) {
    CombatActorVars *state;
    float angle;
    float radius;

    angle = fast_arc_tan(actor->position[0] - target_pos[0],
                          actor->position[1] - target_pos[1]);
    angle += math_random_float_range(-DEG(45), DEG(45));
    radius = math_random_float_range(-2.0f, 2.0f) + 8.0f;
    state = actor->pvars;
    qcopy(state->target, target_pos);
    state->target[0] += radius * FastCos(angle);
    state->target[1] += radius * FastSin(angle);
}
