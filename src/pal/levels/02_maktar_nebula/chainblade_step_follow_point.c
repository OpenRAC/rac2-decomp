#include "common.h"
#include "structs/moby.h"
#include "pvars/chainblade.h"
#include "structs/vector.h"

extern float fast_vec_dist(char *, char *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(char *, char *, float);
extern void FastVecAdd(void *, void *, void *);
extern float FastCos(float);
extern float FastSin(float);

/* Moves the Chainblade's follow point towards its goal point, snapping to it when close and curving the path otherwise. */
void chainblade_step_follow_point_pal(Moby *self) {
    ChainbladeVars *state = self->pvars;
    char *dst = (char *)state->anchor;
    char *src = state->waypoint;
    float v[4];

    if (fast_vec_dist(dst, src) < 1.0000001f) {
        *(VecQuad *)dst = *(VecQuad *)src;
    } else {
        FastVecSub(v, src, dst);
        vec_scale_to_length((char *)v, (char *)v, 1.0000001f);
        v[0] = v[0] * FastCos(state->orbit_angle) -
               v[1] * FastSin(state->orbit_angle);
        v[1] = v[0] * FastSin(state->orbit_angle) +
               v[1] * FastCos(state->orbit_angle);
        FastVecAdd(dst, dst, v);
    }
}
