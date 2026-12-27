#include "common.h"
#include "structs/path.h"
#include "structs/collision.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/hero.h"
#include "vector_math.h"
#include "game/collision.h"

/* Quadword copies, the spelling that reaches lq/sq. */



extern LevelPath *g_paths_l14[];


/* Follows a path: when the object is close to the current point it moves to the next (or previous) point, and returns 0 when the path ends. */
s32 path_advance(Moby *self, char *point, s32 route, s16 *index, s32 reverse, f32 radius) {
    LevelPath *path = g_paths_l14[route];
    qcopy(point, (char *)&path->points[*index]);
    if (reverse) {
        if (vec_distance_xy(self->position, point) < radius) --*index;
        if (*index < 0) {
            *index = *(u16 *)&path->count - 1;
            return 0;
        }
    } else {
        if (vec_distance_xy(self->position, point) < radius) ++*index;
        if (*index >= path->count) {
            *index = 0;
            return 0;
        }
    }
    return 1;
}
