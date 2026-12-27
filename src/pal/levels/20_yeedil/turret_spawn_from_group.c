#include "common.h"
#include "game/moby.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "pvars/group_turret.h"
extern int g_moby_group_count_l20[] __attribute__((sda));
extern Moby *g_moby_pool_start_l20[] __attribute__((sda));
extern char *g_moby_group_lists_l20[];
extern int g_turret_light_color __attribute__((sda));
extern void anim_start_blended_pal(void *, int, int, int);

/* Wakes an idle turret from a group of objects, places it at a position facing a direction, and returns it (or null if none is free). */
char *turret_spawn_from_group_pal(int parent, int group_index, float *position, float *direction) {
    char *idp = g_moby_group_lists_l20[group_index];
    Moby *found = 0;

    if ((group_index & 0xFF) == 0xFF || g_moby_group_count_l20[0] < group_index || idp == 0) goto end;
    for (;;) {
        Moby *moby = &g_moby_pool_start_l20[0][*(u16 *)idp & 0x7FFF];

        if (moby == 0) {
            goto end;
        }
        if (moby->state == 1) {
            found = moby;
            goto end;
        }
        idp += 2;
        if ((group_index & 0xFF) == 0xFF || g_moby_group_count_l20[0] < group_index || idp == 0) goto end;
        if (*(s16 *)(idp - 2) >= 0) {
            continue;
        }
        if (idp == g_moby_group_lists_l20[group_index]) {
            continue;
        }
        break;
    }
end:
    if (found != 0) {
        GroupTurretVars *state;
        char *pos;

        found->flags = (found->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
        found->collision = found->pclass->collision;
        anim_start_blended_pal(found, 0, 0, 0xC);
        moby_set_light_color(found, g_turret_light_color);
        if (math_random_int_below(2) != 0) {
            found->flags |= MOBY_MIRRORED;
        } else {
            found->flags &= ~MOBY_MIRRORED;
        }
        state = found->pvars;
        pos = found->position;
        qcopy(pos, position);
        qcopy(state->position, position);
        qcopy(state->direction, direction);
        *(int *)&found->parent = parent;
        moby_set_state(found, 2, -1);
        vec_scale_to_length(state->target, direction, math_random_float_range(20.0f, 30.0f));
        FastVecAdd(state->target, state->target, pos);
        state->target[2] = position[2];
        state->health = (float)state->max_health;
        found->rot[2] = fast_arc_tan(direction[0], direction[1]);
        state->angle = math_random_angle();
        state->health = (float)state->max_health;
    }
    return found;
}
