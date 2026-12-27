#include "common.h"
#include "structs/path.h"
#include "structs/cuboid.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/collision.h"
#include "vector_math.h"

#include "pvars/snivelak_aiming_and_debris.h"
#include "structs/moby.h"

extern LevelPath *g_paths_l16[];

/* Steers the object toward the next point of its path (the state's table and cursor at
   0x294/0x2A4); advances the cursor once within half a unit, and returns 1 when the path is done. */
s32 path_follow_points_pal(Moby *moby)
{
    float point[4] __attribute__((aligned(16)));
    float step[4] __attribute__((aligned(16)));
    SnivelakAimingAndDebrisVars *state = moby->pvars;
    LevelPath *path = g_paths_l16[state->path];

    if (state->path_point >= path->count)
        return 1;
    qcopy(point, &path->points[state->path_point]);
    FastVecSub(step, point, moby->position);
    vec_scale_to_length(step, step, 0.24000001f);
    hero_set_control_motion_and_step(moby, step);
    if (state->third_part_lost != 0) {
        if (fast_vec_dist(moby->position, point) < 0.5f)
            state->path_point++;
    } else {
        if (vec_distance_xy(moby->position, point) < 0.5f)
            state->path_point++;
    }
    return 0;
}
