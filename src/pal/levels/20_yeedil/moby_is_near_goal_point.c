#include "common.h"
#include "structs/path.h"
#include "vector_math.h"
#include "game/moby.h"

#include "structs/moby.h"
extern LevelPath *g_paths_l20[];

/* Tells whether this object is done or close enough to its goal point. */
s32 moby_is_near_goal_point_pal(char *moby_arg, s32 path_arg) {
    Moby *moby = moby_arg;
    s32 path_index = path_arg;
    char *state;
    s32 result;
    f32 distance;

    state = moby->pvars;
    result = path_check_entry_for_moby(moby, path_index);
    if (result == 0) {
        if (path_index != -1) {
            distance = vec_distance_xy(moby->position,
                               (char *)&g_paths_l20[path_index]->points[*(s16 *)(state + 0x1CA)].x);
            if (!(*(f32 *)(state + 0x134) > distance)) {
            } else {
                result = 1;
            }
        }
    }
    return result;
}
