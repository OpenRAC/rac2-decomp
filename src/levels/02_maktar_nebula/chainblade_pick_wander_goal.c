#include "common.h"
#include "structs/moby.h"
#include "pvars/chainblade.h"
#include "structs/vector.h"

/* func_L02_003D4E00 is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give retail's grouped `lq`/`sq`
   with register addresses and keep the instructions around the copy on their own side of it. */


extern int g_chainblade_landing_point __attribute__((sda));

extern float vec_distance_xy(char *, void *);

/* (out, source vector, 13.0f, 45.0f, 0.2f, 0.2f): its own draft is nonmatching/levels/func_L02_003D5E40.c. */
extern void PlacePointWithPolarJitter(char *, float *, float, float, float, float);

/* Moves the Chainblade's wander goal to a random spot near the target, and back to the arena centre if it strays too far. */
void chainblade_pick_wander_goal(Moby *self) {
    ChainbladeVars *state = self->pvars;
    float vec[4];

    *(VecQuad *)vec = *(VecQuad *)(((char *)state->target) + 0x10);
    vec[2] += 1.0f;
    *(VecQuad *)state->waypoint = *(VecQuad *)self->position;
    PlacePointWithPolarJitter(state->waypoint, vec, 13.0f, 45.0f, 0.2f, 0.2f);
    if (vec_distance_xy(state->waypoint, &g_chainblade_landing_point) > 10.0f) {
        *(VecQuad *)state->waypoint = *(VecQuad *)&g_chainblade_landing_point;
        state->waypoint[2] += 1.0f;
    }
}
