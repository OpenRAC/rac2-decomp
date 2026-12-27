#include "common.h"
#include "pvars/space_tourist.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"

#include "structs/vector.h"
extern u16 *g_moby_group_lists_l12[];
extern Moby *g_moby_pool_start_l12 MACRO_ADDR;
extern void anim_start_blended_pal(void *, s32, s32, s32);

/* Finds an idle launch object in the given group and starts it moving from a position toward a target. Returns 1 when one was started. */
s32 space_tourist_launch_pal(s32 id, void *pos, void *target)
{
    f32 p[4] __attribute__((aligned(16))), t[4] __attribute__((aligned(16)));
    f32 *pp = p, *tp = t;
    u16 *list;
    s32 result = 0;
    list = g_moby_group_lists_l12[id];
    vec_copy(p, pos);
    vec_copy(t, target);
    if (!list) return 0;
    do {
        u16 packed = *list;
        Moby *object = &g_moby_pool_start_l12[packed & 0x7FFF];
        if (object->oclass == MOBY_CLASS_SPACE_TOURIST && object->state == TOURIST_IS_GONE) {
            SpaceTouristVars *vars = object->pvars;
            result = 1;
            object->flags = (object->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
            object->collision = object->pclass->collision;
            qcopy(object->position, pp);
            qcopy(vars->goal, tp);
            object->rot[2] = fast_arc_tan(tp[0] - object->position[0], tp[1] - object->position[1]);
            object->rot[0] = 0;
            object->rot[1] = 0;
            anim_start_blended_pal(object, 2, 0, 2);
            object->state = TOURIST_COMES_IN;
            vars->speed = math_random_float_range(5.5f, 6.5f) * 0.020000001f;
            vars->path_point = 0;
            vars->last_point = 0;
            refresh_moby_spatial_bounds(object);
            break;
        }
    } while ((s16)*list++ >= 0);
    return result;
}
