#include "common.h"
#include "pvars/combat_actor.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float fast_arc_tan(float, float);
extern float math_random_float_range(float, float);
extern float FastCos(float);
extern float FastSin(float);

/* Moves the actor's effect point to a spot around the target position at arg1: the heading from
   the target to the actor plus up to a quarter turn either way, at a distance of 8 plus or minus
   2; the point is copied from arg1 into the state (+0x4A0) and then offset in x and y. */
/* Picks a random spot near the target for the actor to walk to, about 8 units away. */
void actor_pick_approach_point(Moby *actor, char *target_pos) {
    CombatActorVars *state;
    float angle;
    float radius;

    angle = fast_arc_tan(actor->position[0] - *(float *)target_pos,
                          actor->position[1] - *(float *)(target_pos + 4));
    angle += math_random_float_range(-0.78539824f, 0.78539824f);
    radius = math_random_float_range(-2.0f, 2.0f) + 8.0f;
    state = actor->pvars;
    qcopy(state->target, target_pos);
    state->target[0] += radius * FastCos(angle);
    state->target[1] += radius * FastSin(angle);
}
