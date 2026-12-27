#include "common.h"
#include "structs/vector.h"
#include "structs/path.h"
#include "pvars/maktar_path_follower.h"
#include "structs/moby.h"
#include "vector_math.h"

extern LevelPath *g_paths_l02[];

/* Prepares the actor's path (built with -g: the line labels pad the two divisions with nops).
   The table entry the state names holds a count and 16-byte points from +0x10: the fourth float
   of each point but the last becomes the distance to the next one, the points are summed and
   scaled by 1/(count - 1) into the centre at +0x20, the largest fast_vec_dist distance from the
   centre plus the margin at +4 becomes the radius at +0x2C, and two ratios of the entry's float
   at +0x1C become the words at +0x3C and +0x40. The guarded do-while with a second pointer walked beside
   the point index is the loop shape retail has. */
/* Works out the middle and size of a path of points, plus two timing counts, when the actor is set up. */
void path_init_bounds(Moby *actor) {
    MaktarPathFollowerVars *state = actor->pvars;
    LevelPath *entry = g_paths_l02[state->path];
    float pointSum[4];
    int i;
    int j;

    vec_clear_128(pointSum);
    i = 0;
    if (entry->count - 1 > 0) {
        char *nextPoint = (char *)&entry->points[1];

        do {
            Vec4A *point = &entry->points[i];

            point->w = vec_distance_xy(point, nextPoint);
            FastVecAdd(pointSum, pointSum, point);
            nextPoint += 0x10;
            i++;
        } while (i < entry->count - 1);
    }
    FastVecScale(state->path_bounds, pointSum, 1.0f / (float)(entry->count - 1));
    state->path_bounds[3] = 0.0f;
    for (j = 0; j < entry->count; j++) {
        float distance = fast_vec_dist((char *)&entry->points[j], state->path_bounds);

        if (state->path_bounds[3] < distance)
            state->path_bounds[3] = distance;
    }
    state->path_bounds[3] += state->near_distance;
    state->look_ahead_points = FloatToInt(state->look_ahead_distance / entry->points[0].w);
    state->point_step = FloatToInt(state->near_distance / entry->points[0].w);
}
