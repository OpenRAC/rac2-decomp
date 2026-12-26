#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/crawler.h"
extern void FastVecAdd(void *, void *, void *);
extern float math_random_float_range(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern int func_001163B0(void);
extern char *g_path_segment_list;
extern char *g_moby_array[] __attribute__((sda));
extern s32 math_closest_point_on_polygon_edge(void *, void *, void *, int);
extern int coll_test_point_against_shapes(void *, int, int, int, int);

/* Picks the next point the Spitting Dune Crawler wants to walk to, following its path or wandering around the hero. */
void crawler_pick_walk_target(Moby *object)
{
    CrawlerVars *state = object->pvars;
    if (state->shape_index == -1) {
        math_closest_point_on_polygon_edge(state->point, state->point, g_path_segment_list + 0x10, *(int *)g_path_segment_list);
        return;
    }
    {
        char *pos = state->point;
        char *target = pos;
        if (coll_test_point_against_shapes(state->point, state->shape_index, -1, -1, -1)) return;
        if ((func_001163B0() & 1) || state->mood == 2 || state->wander_frames) {
            if (state->handle == -1 || (func_001163B0() & 1)) {
                qcopy(target, state->target_position);
            } else {
                state->point[0] = FastCos(math_random_float_range(-3.1415927f, 3.1415927f)) * 3.0f;
                {
                    float y = FastSin(math_random_float_range(-3.1415927f, 3.1415927f)) * 3.0f;
                    int handle = state->handle;
                    char *entry = g_moby_array[0];
                    state->point[2] = 0;
                    state->point[1] = y;
                    FastVecAdd(target, target, entry + (handle << 8) + 0x10);
                }
            }
        } else {
            state->point[0] = FastCos(math_random_float_range(-3.1415927f, 3.1415927f)) * 3.0f;
            state->point[1] = FastSin(math_random_float_range(-3.1415927f, 3.1415927f)) * 3.0f;
            state->point[2] = 0;
            FastVecAdd(pos, pos, g_hero.motion.pos);
        }
    }
}
