#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"

#include "structs/vector.h"
extern u16 *g_moby_group_lists_l12[];
extern Moby *g_moby_pool_start_l12 MACRO_ADDR;
extern void anim_start_blended_pal(void *, s32, s32, s32);

/* Finds an idle launch object in the given group and starts it moving from a position toward a target. Returns 1 when one was started. */
s32 space_tourist_launch_pal(s32 group_id, void *start_pos, void *target_pos)
{
    f32 start_vec[4] __attribute__((aligned(16))), target_vec[4] __attribute__((aligned(16)));
    f32 *start_ptr = start_vec, *target_ptr = target_vec;
    u16 *group_list;
    s32 result = 0;
    group_list = g_moby_group_lists_l12[group_id];
    vec_copy(start_vec, start_pos);
    vec_copy(target_vec, target_pos);
    if (!group_list) return 0;
    do {
        u16 entry = *group_list;
        Moby *moby = &g_moby_pool_start_l12[entry & 0x7FFF];
        if (moby->oclass == MOBY_CLASS_SPACE_TOURIST && moby->state == 1) {
            u8 *vars = moby->pvars;
            result = 1;
            moby->flags = (moby->flags & 0xFFBE) | 0x1000;
            moby->collision = *(s32 *)(((u8 *)moby->pclass) + 0x10);
            qcopy(moby->position, start_ptr);
            qcopy(vars + 0x740, target_ptr);
            moby->rot[2] = fast_arc_tan(target_ptr[0] - moby->position[0], target_ptr[1] - moby->position[1]);
            moby->rot[0] = 0;
            moby->rot[1] = 0;
            anim_start_blended_pal(moby, 2, 0, 2);
            moby->state = 2;
            *(f32 *)(vars + 0x7AC) = math_random_float_range(5.5f, 6.5f) * 0.020000001f;
            *(s32 *)(vars + 0x794) = 0;
            *(s32 *)(vars + 0x798) = 0;
            refresh_moby_spatial_bounds(moby);
            break;
        }
    } while ((s16)*group_list++ >= 0);
    return result;
}
