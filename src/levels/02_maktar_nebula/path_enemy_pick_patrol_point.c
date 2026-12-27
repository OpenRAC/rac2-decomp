#include "common.h"
#include "structs/path.h"
#include "pvars/path_follower_ai.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"

/* path_enemy_pick_patrol_point is a unit of its own: it needs the opt-in quadword-copy profile
   (-frac2-qcopy, #262), which gives retail's grouped `lq`/`sq` with register addresses. */

extern LevelPath *g_paths_l02[];
extern u16 *g_moby_group_lists_l02[];
extern Moby *g_moby_pool_start_l02[] __attribute__((sda));
extern int g_moby_group_count_l02 __attribute__((sda));


/* Builds the actor's target point: the path's middle point plus an offset of `len` (the distance
   from that middle point to the path's first point) at a random angle (math_random_angle), adjusted by
   path_clamp_move_to_area.  For path step 0 it then walks the group's id list, and when the way from
   the actor to the point passes within 3.0 of an entity that the actor is not itself within 3.0
   of, the point becomes the actor's own position (the 16-byte copy).
   Spelling: the walk is the matched id-list walk (a `for` loop with the redundant `p != 0 &&`
   in its test, which keeps jump.c from duplicating the test), and `p` is looked up from the raw
   group word before `g` takes it; that order gives retail's registers for the entry block. */
/* The update caller also supplies an output pointer; this body derives it from self. */
/* Picks a new spot for the enemy to walk to, near the middle of its path, and avoids spots where it would run into something. */
void path_enemy_pick_patrol_point(Moby *self, char *unused_output) {
    PathFollowerAiVars *state = self->pvars;
    char *rec;
    LevelPath *path;
    Vec4f midPoint, toPoint;
    u16 *idPtr;
    Moby *entity;
    float len, ang;
    int group;

    rec = (char *)state + (state->route_step << 5);
    path = (Vec4f *)g_paths_l02[*(int *)(rec + 0x290)];
    lerp_vector(&midPoint, path->points, (Vec4f *)&path->points[(path->count >> 1)], 0.5f);
    len = fast_vec_dist(&midPoint, path->points);
    ang = math_random_angle();
    state->side_x = FastCos(ang) * len;
    state->side_y = FastSin(ang) * len;
    state->unk_3A8 = 0;
    FastVecAdd(&state->side_x, &state->side_x, &midPoint);
    path_clamp_move_to_area(&midPoint, &state->side_x, &state->side_x, *(int *)(rec + 0x290), 2.0f);
    if (state->route_step != 0)
        return;
    for (idPtr = g_moby_group_lists_l02[state->group], group = state->group;
         (u8)group != 0xFF && group <= g_moby_group_count_l02 && idPtr != 0 &&
         ((idPtr != 0 && (s16)idPtr[-1] >= 0) || idPtr == g_moby_group_lists_l02[group]);
         idPtr++) {
        entity = &g_moby_pool_start_l02[0][*idPtr & 0x7FFF];
        if (entity == 0)
            return;
        math_closest_point_on_segment(&toPoint, self->position, &state->side_x, entity->position);
        if (vec_distance_xy(&toPoint, entity->position) < 3.0f && vec_distance_xy(self->position, entity->position) > 3.0f)
            vec_copy(&state->side_x, self->position);
        group = state->group;
    }
}
