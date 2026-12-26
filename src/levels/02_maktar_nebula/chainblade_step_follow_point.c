#include "common.h"
#include "structs/moby.h"
#include "pvars/chainblade.h"
#include "structs/vector.h"

/* func_L02_003D4ED0 is a unit of its own: it needs the opt-in quadword-copy profile
   (-frac2-qcopy, #262), which gives retail's grouped `lq`/`sq` with register addresses. */


extern float fast_vec_dist(char *, char *);

extern void FastVecSub(void *, void *, void *);

extern void vec_scale_to_length(char *, char *, float);

extern void FastVecAdd(void *, void *, void *);

extern float FastCos(float);

extern float FastSin(float);

/* Moves the Chainblade's follow point towards its goal point, snapping to it when close and curving the path otherwise. */
void chainblade_step_follow_point(Moby *self) {
    ChainbladeVars *state = self->pvars;
    char *current = (char *)state->anchor;
    char *goal = state->waypoint;
    float v[4];

    if (fast_vec_dist(current, goal) < 0.8333334f) {
        *(VecQuad *)current = *(VecQuad *)goal;
    } else {
        FastVecSub(v, goal, current);
        vec_scale_to_length((char *)v, (char *)v, 0.8333334f);
        v[0] = v[0] * FastCos(state->orbit_angle) -
               v[1] * FastSin(state->orbit_angle);
        v[1] = v[0] * FastSin(state->orbit_angle) +
               v[1] * FastCos(state->orbit_angle);
        FastVecAdd(current, current, v);
    }
}
