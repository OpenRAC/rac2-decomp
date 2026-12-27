#include "common.h"
#include "structs/path.h"
#include "structs/collision.h"
#include "vector_math.h"
#include "game/math.h"

#include "structs/moby.h"
#include "pvars/grulch.h"
extern f32 g_fan_var_value SDATA(g_fan_var_value);
extern u16 *g_moby_group_lists_l17[];
extern u8 *g_moby_pool_start_l17[] __attribute__((sda));
extern s32 g_moby_group_count_l17[] __attribute__((sda));

/* Walks the id list of the state's group and sets the state's mode word to 0x57 for every id
   that has an entity, stopping at the first that has none. */
void grulch_activate_group_members_pal(Moby *moby)
{
    GrulchVars *state = moby->pvars;
    u16 *group_ids;
    u8 *entity;

    for (group_ids = g_moby_group_lists_l17[state->group];
         (state->group & 0xFF) != 0xFF && state->group <= g_moby_group_count_l17[0] && group_ids != 0 &&
         ((group_ids != 0 && (s16)group_ids[-1] >= 0) || group_ids == g_moby_group_lists_l17[state->group]);
         group_ids++) {
        entity = g_moby_pool_start_l17[0] + ((*group_ids & 0x7FFF) << 8);
        if (entity == 0)
            break;
        state->timer_440 = 0x3E;
    }
}
