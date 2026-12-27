#include "common.h"
#include "pvars/space_tourist.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/moby.h"
extern u16 *g_moby_group_lists_l12[];
extern Moby *g_moby_pool_start_l12 MACRO_ADDR;
/* Finds a waiting Space Tourist in the list, moves it to the given spot and sends it off toward
   the target. Returns 1 if one was launched. */
s32 space_tourist_launch(s32 id, void *pos, void *target)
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
            SpaceTouristVars *state = object->pvars;
            result = 1;
            object->flags = (object->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
            object->collision = object->pclass->collision;
            qcopy(object->position, pp);
            qcopy(state->goal, tp);
            object->rot[2] = fast_arc_tan(tp[0] - object->position[0], tp[1] - object->position[1]);
            object->rot[0] = 0;
            object->rot[1] = 0;
            anim_start_blended(object, 2, 0, 2);
            object->state = TOURIST_COMES_IN;
            state->speed = math_random_float_range(5.5f, 6.5f) * 0.016666668f;
            state->path_point = 0;
            state->last_point = 0;
            refresh_moby_spatial_bounds(object);
            break;
        }
    } while ((s16)*list++ >= 0);
    return result;
}
