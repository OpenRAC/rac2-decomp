#include "names.h"
/* func_PAL_L17_003D0B70, the PAL copy of func_L17_003CC850: the same C, where 1.0f / 60.0f becomes
   0.020000001f; 0.0011111112544313073f becomes 0.0015584417f; 0.0005555556272156537f becomes
   0.0007894737f. */
#include "common.h"
#include "structs/moby.h"

extern f32 FastSin(f32);

typedef int TI128 __attribute__((mode(TI)));

typedef struct {
    u8 pad00[0x80];
    f32 x;
    f32 y;
    f32 z;
    u8 pad8C[0x340 - 0x8C];
    s32 w340;
} L17Player;

extern L17Player g_hero_state;
extern f32 g_fan_var_value SDATA(D_L17_001B04BC);
extern f32 fast_arc_tan(f32, f32);
extern f32 FastDiffRots(f32, f32);
extern f32 FastCos(f32);
extern f32 ApproachValue(void *, f32, f32);
extern void add_vectors(void *, void *, void *);

extern s32 coll_is_point_inside_bounds(u8 *obj, TI128 *a1, f32 f1, f32 f2);
void fan_l17_update_pal(Moby *obj)
{
    f32 *vars = obj->pvars;
    TI128 here __attribute__((aligned(16)));
    f32 dir[4] __attribute__((aligned(16)));

    vars[2] = g_fan_var_value;
    switch (obj->state) {
    case 0:
        obj->position[2] = obj->position[2] - 0.05f;
        obj->state = 1;
        obj->flags |= 0x41;
        break;
    case 1:
        break;
    case 2:
        if (!(g_hero_state.z < obj->position[2])) {
            break;
        }
        if (!(FastDiffRots(obj->rot[2],
                          fast_arc_tan(g_hero_state.x - obj->position[0],
                                      g_hero_state.y - obj->position[1])) < 1.5707965f)) {
            break;
        }
        if (g_hero_state.w340 != 0) {
            break;
        }
        obj->state = 3;
        vars[3] = 0;
        /* fall through */
    case 3:
        if (g_hero_state.w340 != 0) {
            obj->state = 1;
            break;
        }
        here = *(TI128 *)&g_hero_state.x;
        if (coll_is_point_inside_bounds(obj, &here, 60.0f, 2.5f)) {
            ApproachValue(vars + 3, vars[2] * (0.020000001f), vars[2] * 0.0015584417f);
        } else {
            ApproachValue(vars + 3, 0.0f, vars[2] * 0.0007894737f);
        }
        dir[0] = FastCos(obj->rot[2]) * vars[3];
        dir[1] = FastSin(obj->rot[2]) * vars[3];
        dir[2] = 0;
        add_vectors(&here, (u8 *)&g_hero_state + 0x100, dir);
        break;
    }
    if (obj->state != 3) {
        if (obj->position[2] <= g_hero_state.z) {
            *(TI128 *)dir = *(TI128 *)&g_hero_state.x;
            if (coll_is_point_inside_bounds(obj, (TI128 *)dir, vars[0], vars[1])) {
                obj->state = 2;
                return;
            }
        }
        if (obj->state != 3) {
            obj->state = 1;
        }
    }
}
