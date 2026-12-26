#include "include_asm.h"
#include "structs/moby.h"
#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* Quadword copies, the spelling that reaches lq/sq. */

extern int hero_is_current_selected_id(char *object);

extern int CollLine(void *a, void *b, int mode, void *self, int flag);


extern int g_tether_l14_hit_result;

extern char *g_effect_path_table[];
extern f32 vec_distance_xy(char *, char *);


/* func_L14_003F0E68 is built with -G8: see L14_003DE908-g8.c. */

/* Follows a path: when the object is close to the current point it moves to the next (or previous) point, and returns 0 when the path ends. */
s32 path_advance(Moby *self, char *point, s32 route, s16 *index, s32 reverse, f32 radius) {
    char *path = g_effect_path_table[route];
    qcopy(point, path + 16 + (*index << 4));
    if (reverse) {
        if (vec_distance_xy(self->position, point) < radius) --*index;
        if (*index < 0) {
            *index = *(u16 *)path - 1;
            return 0;
        }
    } else {
        if (vec_distance_xy(self->position, point) < radius) ++*index;
        if (*index >= *(s32 *)path) {
            *index = 0;
            return 0;
        }
    }
    return 1;
}


