#include "include_asm.h"
#include "structs/moby.h"
#include "common.h"

extern char *g_path_l18_table[];
extern f32 fast_vec_dist(void *, void *);

/* Path walker (the func_L14_00423CD0 body without the wrap): copies the current point, steps
   the index once the object is within the radius, and says whether the index is still on the
   path. */
s32 path_step_along_point(Moby *self, char *point, s32 route, s16 *index, s32 reverse, f32 radius) {
    char *path = g_path_l18_table[route];
    qcopy(point, path + 16 + (*index << 4));
    if (reverse) {
        if (fast_vec_dist(self->position, point) < radius) --*index;
        if (*index < 0)
            return 0;
    } else {
        if (fast_vec_dist(self->position, point) < radius) ++*index;
        if (*index >= *(s32 *)path)
            return 0;
    }
    return 1;
}
