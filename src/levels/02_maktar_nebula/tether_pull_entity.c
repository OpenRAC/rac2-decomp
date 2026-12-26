#include "common.h"
#include "pvars/tether.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* func_L02_003E8CE8 is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give retail's grouped `lq`/`sq`
   with register addresses and keep the instructions around the copy on their own side of it;
   -g gives the two nops retail has before its `div.s` (a -g unit's line labels). */



extern char *g_moby_l02_pool[3] __attribute__((sda));
extern float g_tether_pull_height __attribute__((sda));
extern float g_tether_pull_step_limit __attribute__((sda));
extern float g_tether_spring_stiffness __attribute__((sda));
extern float g_tether_pull_damping __attribute__((sda));

extern void FastVecSub(void *, void *, void *);
extern float FastVecLength(void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern float ApproachValue(float *, float, float);

/* Steers the entity named by the state's first word toward the actor's position (lifted by
   D_L02_001B0C00): when it is the entity the player holds, the offset is first eased through
   func_002AA2E8; the entity's position then gets a spring term (distance times 1/3600 times
   D_L02_001B0C08) and a damping term (the speed over D_L02_001B0C0C) added to the velocity at
   state+0x10, and the velocity added to the position. */
void tether_pull_entity(Moby *actor) {
    TetherVars *state = actor->pvars;
    char *target = g_moby_l02_pool[0] + (state->linked_moby << 8);
    float pos[4];
    float vec[4];
    float diff[4];
    float spring[4];
    float damp[4];
    float step;
    float *goal;
    float distance;
    float speed;

    *(VecQuad *)pos = *(VecQuad *)actor->position;
    pos[2] += g_tether_pull_height;
    if (g_hero.lock_moby == target) {
        FastVecSub(vec, g_hero.motion.body_center, pos);
        step = FastVecLength(vec);
        ApproachValue(&step, 0.1f, g_tether_pull_step_limit);
        vec_scale_to_length(vec, vec, step);
        FastVecAdd(vec, vec, pos);
    } else {
        *(VecQuad *)vec = *(VecQuad *)pos;
    }
    goal = vec;
    FastVecSub(diff, target + 0x10, goal);
    distance = FastVecLength(diff);
    speed = FastVecLength(state->velocity);
    distance = distance * 0.00027777778f;
    speed = speed / g_tether_pull_damping;
    vec_scale_to_length(spring, diff, -(g_tether_spring_stiffness * distance));
    vec_scale_to_length(damp, state->velocity, -speed);
    FastVecAdd(state->velocity, state->velocity, spring);
    FastVecAdd(state->velocity, state->velocity, damp);
    FastVecAdd(target + 0x10, target + 0x10, state->velocity);
}
