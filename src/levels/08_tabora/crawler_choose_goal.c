#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/crawler.h"
#include "vector_math.h"
#include "game/moby.h"
extern Moby *g_moby_pool_start_l08[] __attribute__((sda));
extern void crawler_pick_walk_target(char *);

/* Picks a new walking goal for the Spitting Dune Crawler, steers it away from nearby creatures and its mount, then refines the goal. */
void crawler_choose_goal(Moby *object) {
    float delta[4];
    char *other;
    CrawlerVars *state = object->pvars;

    if (state->wander_frames && vec_distance_xy(object->position, g_hero.motion.pos) < 8.0f) {
        FastVecSub(delta, object->position, g_hero.motion.pos);
        delta[2] = 0;
        vec_scale_to_length(delta, delta, 8.0f);
        FastVecAdd(state->point, object->position, delta);
    } else if (state->mood != 2 && !math_random_int_below(2)) {
        state->point[0] = FastCos(math_random_float_range(-PI, PI)) * 3.0f;
        {
            float y = FastSin(math_random_float_range(-PI, PI)) * 3.0f;
            state->point[2] = 0;
            state->point[1] = y;
            FastVecAdd(state->point, state->point, g_hero.motion.pos);
        }
    } else {
        state->point[0] = FastCos(math_random_float_range(-PI, PI)) * 8.0f;
        {
            float y = FastSin(math_random_float_range(-PI, PI)) * 8.0f;
            state->point[2] = 0;
            state->point[1] = y;
            FastVecAdd(state->point, state->point, object->position);
        }
    }
    other = 0;
    GetFirstMobyInGroup(&other, (unsigned char)(s8)object->group, 0, 0);
    while (other) {
        float distance = vec_distance_xy(object->position, other + 0x10);
        if (distance < 3.0f) {
            FastVecSub(delta, object->position, other + 0x10);
            vec_scale_to_length(delta, delta, 4.0f / distance);
            FastVecAdd(state->point, state->point, delta);
        }
        GetNextMobyInGroup(&other, other, 0, 0);
    }
    if (state->moby_index_468 != -1) {
        Moby *mount = &g_moby_pool_start_l08[0][state->moby_index_468];
        if (mount && (unsigned char)(char)mount->state != MOBY_FREE && (unsigned char)(char)mount->state != MOBY_DELETED &&
            (vec_distance_xy(object->position, mount->position) < 3.6f ||
             vec_distance_xy(state->point, g_moby_pool_start_l08[0][state->moby_index_468].position) < 3.6f)) {
            FastVecSub(delta, object->position, g_moby_pool_start_l08[0][state->moby_index_468].position);
            delta[2] = 0;
            vec_scale_to_length(delta, delta, 5.0f);
            FastVecAdd(state->point, delta, object->position);
        }
    }
    state->point[2] = object->position[2];
    crawler_pick_walk_target(object);
}
