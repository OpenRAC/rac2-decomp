#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "pvars/chainblade.h"
#include "structs/vector.h"
#include "vector_math.h"

/* chainblade_step_follow_point is a unit of its own: it needs the opt-in quadword-copy profile
   (-frac2-qcopy, #262), which gives retail's grouped `lq`/`sq` with register addresses. */


/* Moves the Chainblade's follow point towards its goal point, snapping to it when close and curving the path otherwise. */
void chainblade_step_follow_point(Moby *self) {
    ChainbladeVars *state = self->pvars;
    char *current = (char *)state->anchor;
    char *goal = state->waypoint;
    float v[4];

    if (fast_vec_dist(current, goal) < PER_SEC(50)) {
        vec_copy(current, goal);
    } else {
        FastVecSub(v, goal, current);
        vec_scale_to_length((char *)v, (char *)v, PER_SEC(50));
        v[0] = v[0] * FastCos(state->orbit_angle) -
               v[1] * FastSin(state->orbit_angle);
        v[1] = v[0] * FastSin(state->orbit_angle) +
               v[1] * FastCos(state->orbit_angle);
        FastVecAdd(current, current, v);
    }
}
