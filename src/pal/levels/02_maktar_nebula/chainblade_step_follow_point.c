#include "common.h"
#include "structs/moby.h"
#include "pvars/chainblade.h"

typedef int TI128 __attribute__((mode(TI)));
extern float fast_vec_dist(char *, char *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(char *, char *, float);
extern void FastVecAdd(void *, void *, void *);
extern float FastCos(float);
extern float FastSin(float);

/* Moves the Chainblade's follow point towards its goal point, snapping to it when close and curving the path otherwise. */
void chainblade_step_follow_point_pal(Moby *self) {
    ChainbladeVars *state = self->pvars;
    char *dst = (char *)state + 0x2D0;
    char *src = state->unk_2C0;
    float v[4];

    if (fast_vec_dist(dst, src) < 1.0000001f) {
        *(TI128 *)dst = *(TI128 *)src;
    } else {
        FastVecSub(v, src, dst);
        vec_scale_to_length((char *)v, (char *)v, 1.0000001f);
        v[0] = v[0] * FastCos(state->unk_308) -
               v[1] * FastSin(state->unk_308);
        v[1] = v[0] * FastSin(state->unk_308) +
               v[1] * FastCos(state->unk_308);
        FastVecAdd(dst, dst, v);
    }
}
