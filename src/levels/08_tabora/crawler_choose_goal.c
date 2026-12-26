#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/crawler.h"
extern float vec_distance_xy(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float math_random_float_range(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern char *g_moby_array[] __attribute__((sda));
extern int math_random_int_below(int);
extern int GetFirstMobyInGroup(void *, int, int, int);
extern int GetNextMobyInGroup(void *, void *, int, int);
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
        state->point[0] = FastCos(math_random_float_range(-3.1415927f, 3.1415927f)) * 3.0f;
        {
            float y = FastSin(math_random_float_range(-3.1415927f, 3.1415927f)) * 3.0f;
            state->point[2] = 0;
            state->point[1] = y;
            FastVecAdd(state->point, state->point, g_hero.motion.pos);
        }
    } else {
        state->point[0] = FastCos(math_random_float_range(-3.1415927f, 3.1415927f)) * 8.0f;
        {
            float y = FastSin(math_random_float_range(-3.1415927f, 3.1415927f)) * 8.0f;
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
        char *mount = g_moby_array[0] + (state->moby_index_468 << 8);
        if (mount && (unsigned char)mount[0x20] != 0xFE && (unsigned char)mount[0x20] != 0xFD &&
            (vec_distance_xy(object->position, mount + 0x10) < 3.6f ||
             vec_distance_xy(state->point, g_moby_array[0] + (state->moby_index_468 << 8) + 0x10) < 3.6f)) {
            FastVecSub(delta, object->position, g_moby_array[0] + (state->moby_index_468 << 8) + 0x10);
            delta[2] = 0;
            vec_scale_to_length(delta, delta, 5.0f);
            FastVecAdd(state->point, delta, object->position);
        }
    }
    state->point[2] = object->position[2];
    crawler_pick_walk_target(object);
}
