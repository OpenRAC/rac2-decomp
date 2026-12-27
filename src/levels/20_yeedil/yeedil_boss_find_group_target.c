#include "common.h"
#include "structs/moby.h"
#include "pvars/yeedil_boss.h"
#include "game/moby.h"
#include "vector_math.h"

extern unsigned int moby_get_targeted_flag(char *);
extern Moby *g_moby_pool_start_l20;
extern unsigned short *g_moby_group_lists_l20[];
extern int g_moby_group_count_l20 __attribute__((sda));

/* Returns the object at state+0x238 unless moby_is_first_state or moby_get_targeted_flag rejects
   it; then the member of the group at state+0x218 nearest to this object (within 200,
   skipping those moby_is_state_six accepts), or 0.  The loop is the group-iteration form used
   by group_sync_counter. */
/* Chooses a target for the enemy. It keeps its current one if that is still good, otherwise the nearest valid object of its group within 200 units. */
char *yeedil_boss_find_group_target(Moby *object)
{
    YeedilBossVars *state = object->pvars;
    Moby *candidate = &g_moby_pool_start_l20[state->child_index];
    Moby *best;
    unsigned short *p;
    Moby *e;
    float closest;

    if (!moby_is_first_state(candidate) && !moby_get_targeted_flag(candidate)) {
        return (char *)candidate;
    }
    best = 0;
    closest = 200.0f;
    for (p = g_moby_group_lists_l20[state->wave_group];
         (state->wave_group & 0xFF) != 0xFF && state->wave_group <= g_moby_group_count_l20 && p != 0 &&
         ((p != 0 && (short)p[-1] >= 0) || p == g_moby_group_lists_l20[state->wave_group]);
         p++) {
        e = &g_moby_pool_start_l20[*p & 0x7FFF];
        if (e == 0)
            break;
        if (!moby_is_state_six(e)) {
            float distance = vec_distance_xy(e->position, object->position);
            if (distance < closest) {
                closest = distance;
                best = e;
            }
        }
    }
    return (char *)best;
}
