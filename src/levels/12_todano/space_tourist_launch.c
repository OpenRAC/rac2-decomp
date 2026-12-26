#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/moby.h"
extern u16 *g_moby_l12_group_lists[];
extern u8 *g_moby_list_start MACRO_ADDR;
/* Finds a waiting Space Tourist in the list, moves it to the given spot and sends it off toward
   the target. Returns 1 if one was launched. */
s32 space_tourist_launch(s32 id, void *pos, void *target)
{
    f32 p[4] __attribute__((aligned(16))), t[4] __attribute__((aligned(16)));
    f32 *pp = p, *tp = t;
    u16 *list;
    s32 result = 0;
    list = g_moby_l12_group_lists[id];
    *(VecQuad *)p = *(VecQuad *)pos;
    *(VecQuad *)t = *(VecQuad *)target;
    if (!list) return 0;
    do {
        u16 packed = *list;
        Moby *object = g_moby_list_start + ((packed & 0x7FFF) << 8);
        if (object->oclass == MOBY_CLASS_SPACE_TOURIST && (object->state) == 1) {
            u8 *state = object->pvars;
            result = 1;
            object->flags = (object->flags & 0xFFBE) | 0x1000;
            object->collision = *(s32 *)(*(u8 **)((char *)object + 0x24) + 0x10);
            qcopy(object->position, pp);
            qcopy(state + 0x740, tp);
            object->rot[2] = fast_arc_tan(tp[0] - object->position[0], tp[1] - object->position[1]);
            *(s32 *)((char *)object + 0xF0) = 0;
            *(s32 *)((char *)object + 0xF4) = 0;
            anim_start_blended(object, 2, 0, 2);
            object->state = 2;
            *(f32 *)(state + 0x7AC) = math_random_float_range(5.5f, 6.5f) * 0.0166666675f;
            *(s32 *)(state + 0x794) = 0;
            *(s32 *)(state + 0x798) = 0;
            refresh_moby_spatial_bounds(object);
            break;
        }
    } while ((s16)*list++ >= 0);
    return result;
}
