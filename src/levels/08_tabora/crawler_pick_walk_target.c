#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/crawler.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
extern char *g_path_segment_list;
extern Moby *g_moby_pool_start_l08[] __attribute__((sda));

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
        if ((rand() & 1) || state->mood == 2 || state->wander_frames) {
            if (state->handle == -1 || (rand() & 1)) {
                qcopy(target, state->target_position);
            } else {
                state->point[0] = FastCos(math_random_float_range(-PI, PI)) * 3.0f;
                {
                    float y = FastSin(math_random_float_range(-PI, PI)) * 3.0f;
                    int handle = state->handle;
                    char *entry = g_moby_pool_start_l08[0];
                    state->point[2] = 0;
                    state->point[1] = y;
                    FastVecAdd(target, target, entry + (handle << 8) + 0x10);
                }
            }
        } else {
            state->point[0] = FastCos(math_random_float_range(-PI, PI)) * 3.0f;
            state->point[1] = FastSin(math_random_float_range(-PI, PI)) * 3.0f;
            state->point[2] = 0;
            FastVecAdd(pos, pos, g_hero.motion.pos);
        }
    }
}
