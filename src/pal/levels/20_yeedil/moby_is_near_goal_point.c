#include "common.h"
#include "structs/path.h"
#include "vector_math.h"
#include "game/moby.h"

#include "structs/moby.h"
extern LevelPath *g_paths_l20[];

/* Tells whether this object is done or close enough to its goal point. */
s32 moby_is_near_goal_point_pal(char *moby_in, s32 table_id) {
    Moby *moby = moby_in;
    s32 id = table_id;
    char *vars;
    s32 result;
    f32 distance;

    vars = moby->pvars;
    result = path_check_entry_for_moby(moby, id);
    if (result == 0) {
        if (id != -1) {
            distance = vec_distance_xy(moby->position,
                               (char *)&g_paths_l20[id]->points[*(s16 *)(vars + 0x1CA)].x);
            if (!(*(f32 *)(vars + 0x134) > distance)) {
            } else {
                result = 1;
            }
        }
    }
    return result;
}
