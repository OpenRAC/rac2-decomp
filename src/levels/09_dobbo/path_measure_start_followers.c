#include "common.h"
#include "structs/path.h"
#include "pvars/patrol_drone.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"

/* Measures the two path lists' segment lengths and restarts both followers on the first list when the speed is set. */

extern LevelPath *g_paths_l09[];

/* Stores each segment's length in two paths and sums each total, without the closing segment. If
   the start value at pvars+0x430 is nonzero, places two followers that fraction of the way
   along, else resets them to the start. */
void path_measure_start_followers(Moby *moby) {
    PatrolDroneVars *pvars = moby->pvars;
    LevelPath *points;
    s32 i;
    f32 segment_length;

    points = (unsigned char *)g_paths_l09[(u32)pvars->path];
    pvars->path_distance = 0.0f;
    for (i = 0; i < points->count; i++) {
        segment_length = fast_vec_dist((unsigned char *)&points->points[i],
                          (unsigned char *)&points->points[((i + 1) % points->count)]);
        points->points[i].w = segment_length;
        if (i != points->count - 1)
            pvars->path_distance = pvars->path_distance + segment_length;
    }
    points = (unsigned char *)g_paths_l09[(u32)pvars->start_path];
    pvars->goal_distance = 0.0f;
    for (i = 0; i < points->count; i++) {
        segment_length = fast_vec_dist((unsigned char *)&points->points[i],
                          (unsigned char *)&points->points[((i + 1) % points->count)]);
        points->points[i].w = segment_length;
        if (i != points->count - 1)
            pvars->goal_distance = pvars->goal_distance + segment_length;
    }
    if (pvars->path_side != 0.0f) {
        LevelPath *path = g_paths_l09[(u32)pvars->path];
        pvars->save = 0;
        pvars->keep = 0.0f;
        Spline_AdvanceByDistance((s32)path, (s32)moby->position, (s32)&pvars->save, (s32)&pvars->keep,
                      pvars->wrap, pvars->path_side * pvars->path_distance);
        pvars->point_fraction = 0.0f;
        pvars->point_index = 0;
        /* Both followers are placed on the first path, the second one using the other path's
           total length. */
        Spline_AdvanceByDistance((s32)path, (s32)moby->position, (s32)&pvars->point_index, (s32)&pvars->point_fraction,
                      pvars->wrap, pvars->path_side * pvars->goal_distance);
    } else {
        pvars->point_index = 0;
        pvars->save = 0;
        pvars->point_fraction = 0.0f;
        pvars->keep = 0.0f;
    }
}
