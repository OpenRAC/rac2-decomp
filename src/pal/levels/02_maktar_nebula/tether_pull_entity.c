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
void tether_pull_entity_pal(Moby *moby) {
    TetherVars *state = moby->pvars;
    Moby *target = g_moby_pool_start_l02[0] + (state->linked_moby << 8);
    float point[4];
    float hero_dir[4];
    float diff[4];
    float spring[4];
    float damp[4];
    float step;
    float *aim_point;
    float spring_len;
    float damp_len;

    vec_copy(point, moby->position);
    point[2] += g_tether_pull_height;
    if (g_hero.lock_moby == target) {
        FastVecSub(hero_dir, g_hero.motion.body_center, point);
        step = FastVecLength(hero_dir);
        ApproachValue(&step, 0.1f, g_tether_pull_step_limit);
        vec_scale_to_length(hero_dir, hero_dir, step);
        FastVecAdd(hero_dir, hero_dir, point);
    } else {
        vec_copy(hero_dir, point);
    }
    aim_point = hero_dir;
    FastVecSub(diff, target->position, aim_point);
    spring_len = FastVecLength(diff);
    damp_len = FastVecLength(state->velocity);
    spring_len = spring_len * PAL_ACCEL(PER_SEC_SQ(1));
    damp_len = damp_len / ((g_tether_pull_damping * 5.0f + 2.0f) * 0.16666667f);
    vec_scale_to_length(spring, diff, -(g_tether_spring_stiffness * spring_len));
    vec_scale_to_length(damp, state->velocity, -damp_len);
    FastVecAdd(state->velocity, state->velocity, spring);
    FastVecAdd(state->velocity, state->velocity, damp);
    FastVecAdd(target->position, target->position, state->velocity);
}
