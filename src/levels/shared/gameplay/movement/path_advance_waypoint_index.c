#include "common.h"
#include "structs/path.h"
#include "structs/moby.h"
#include "game/math.h"
extern LevelPath *g_paths_l18[];

/* Advances or reverses a waypoint index when the object reaches the current point. */
s32 path_advance_waypoint_index(Moby *self, char *point, s32 route, s16 *index, void *reverse, f32 radius) {
    LevelPath *path = g_paths_l18[route];
    qcopy(point, (char *)&path->points[*index]);
    if (reverse) {
        if (vec_distance_squared_xy(self->position, point) < radius * radius) --*index;
        if (*index < 0) {
            *index = *(u16 *)&path->count - 1;
            return 0;
        }
    } else {
        if (vec_distance_squared_xy(self->position, point) < radius * radius) ++*index;
        if (*index >= path->count) {
            *index = 0;
            return 0;
        }
    }
    return 1;
}
