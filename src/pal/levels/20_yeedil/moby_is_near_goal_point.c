#include "common.h"
#include "structs/path.h"
#include "vector_math.h"
#include "game/moby.h"

#include "structs/moby.h"

typedef struct {
    /* 0x000 */ u8 pad_000[0x134];
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ u8 pad_138[0x92];
    /* 0x1CA */ s16 unk_1CA;
} MobyIsNearGoalPointVars;

extern LevelPath *g_paths_l20[];

/* Tells whether this object is done or close enough to its goal point. */
s32 moby_is_near_goal_point_pal(char *moby_in, s32 table_id) {
    Moby *moby = moby_in;
    s32 id = table_id;
    MobyIsNearGoalPointVars *vars;
    s32 result;
    f32 distance;

    vars = moby->pvars;
    result = path_check_entry_for_moby(moby, id);
    if (result == 0) {
        if (id != -1) {
            distance = vec_distance_xy(moby->position,
                               (char *)&g_paths_l20[id]->points[vars->unk_1CA].x);
            if (!(vars->unk_134 > distance)) {
            } else {
                result = 1;
            }
        }
    }
    return result;
}
