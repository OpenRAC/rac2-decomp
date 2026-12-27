#include "common.h"
#include "structs/path.h"
#include "structs/moby.h"
#include "vector_math.h"

extern LevelPath *g_paths_l18[];

/* Path walker (the path_advance body without the wrap): copies the current point, steps
   the index once the object is within the radius, and says whether the index is still on the
   path. */
s32 path_step_along_point(Moby *self, char *point, s32 route, s16 *index, s32 reverse, f32 radius) {
    LevelPath *path = g_paths_l18[route];
    qcopy(point, (char *)&path->points[*index]);
    if (reverse) {
        if (fast_vec_dist(self->position, point) < radius) --*index;
        if (*index < 0)
            return 0;
    } else {
        if (fast_vec_dist(self->position, point) < radius) ++*index;
        if (*index >= path->count)
            return 0;
    }
    return 1;
}
