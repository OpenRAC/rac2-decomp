#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "pvars/tether.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"

/* tether_pull_entity_pal, the PAL copy of tether_pull_entity: the same C and the same unit flags,
   where the spring's 1/3600 becomes 1/2500 and the damping divisor takes PAL's 50 Hz scale,
   PAL_FRAMES(x), in floats. */


extern char *g_moby_pool_start_l02[3] __attribute__((sda));
extern float g_tether_pull_height __attribute__((sda));
extern float g_tether_pull_step_limit __attribute__((sda));
extern float g_tether_spring_stiffness __attribute__((sda));
extern float g_tether_pull_damping __attribute__((sda));


/* Pulls the tethered entity toward the actor with a spring and damping (PAL timings). */
void tether_pull_entity_pal(Moby *actor) {
    TetherVars *state = actor->pvars;
    Moby *target = g_moby_pool_start_l02[0] + (state->linked_moby << 8);
    float pos[4];
    float vec[4];
    float diff[4];
    float spring[4];
    float damp[4];
    float step;
    float *goal;
    float distance;
    float speed;

    vec_copy(pos, actor->position);
    pos[2] += g_tether_pull_height;
    if (g_hero.lock_moby == target) {
        FastVecSub(vec, g_hero.motion.body_center, pos);
        step = FastVecLength(vec);
        ApproachValue(&step, 0.1f, g_tether_pull_step_limit);
        vec_scale_to_length(vec, vec, step);
        FastVecAdd(vec, vec, pos);
    } else {
        vec_copy(vec, pos);
    }
    goal = vec;
    FastVecSub(diff, target->position, goal);
    distance = FastVecLength(diff);
    speed = FastVecLength(state->velocity);
    distance = distance * PAL_ACCEL(PER_SEC_SQ(1));
    speed = speed / ((g_tether_pull_damping * 5.0f + 2.0f) * 0.16666667f);
    vec_scale_to_length(spring, diff, -(g_tether_spring_stiffness * distance));
    vec_scale_to_length(damp, state->velocity, -speed);
    FastVecAdd(state->velocity, state->velocity, spring);
    FastVecAdd(state->velocity, state->velocity, damp);
    FastVecAdd(target->position, target->position, state->velocity);
}
