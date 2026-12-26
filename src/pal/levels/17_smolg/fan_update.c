#include "names.h"
/* func_PAL_L17_003D0B70, the PAL copy of func_L17_003CC850: the same C, where 1.0f / 60.0f becomes
   0.020000001f; 0.0011111112544313073f becomes 0.0015584417f; 0.0005555556272156537f becomes
   0.0007894737f. */
#include "common.h"
#include "pvars/fan.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern f32 FastSin(f32);



extern f32 g_fan_var_value SDATA(D_L17_001B04BC);
extern f32 fast_arc_tan(f32, f32);
extern f32 FastDiffRots(f32, f32);
extern f32 FastCos(f32);
extern f32 ApproachValue(void *, f32, f32);
extern void add_vectors(void *, void *, void *);

extern s32 coll_is_point_inside_bounds(u8 *obj, VecQuad *a1, f32 f1, f32 f2);
void fan_l17_update_pal(Moby *obj)
{
    FanVars *vars = obj->pvars;
    VecQuad here __attribute__((aligned(16)));
    f32 dir[4] __attribute__((aligned(16)));

    vars->full_speed = g_fan_var_value;
    switch (obj->state) {
    case 0:
        obj->position[2] = obj->position[2] - 0.05f;
        obj->state = 1;
        obj->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        break;
    case 1:
        break;
    case 2:
        if (!(g_hero.motion.pos[2] < obj->position[2])) {
            break;
        }
        if (!(FastDiffRots(obj->rot[2],
                          fast_arc_tan(g_hero.motion.pos[0] - obj->position[0],
                                      g_hero.motion.pos[1] - obj->position[1])) < 1.5707965f)) {
            break;
        }
        if (g_hero.grounded_frames != 0) {
            break;
        }
        obj->state = 3;
        vars->speed = 0;
        /* fall through */
    case 3:
        if (g_hero.grounded_frames != 0) {
            obj->state = 1;
            break;
        }
        here = *(VecQuad *)&g_hero.motion;
        if (coll_is_point_inside_bounds(obj, &here, 60.0f, 2.5f)) {
            ApproachValue(&vars->speed, vars->full_speed * (0.020000001f), vars->full_speed * 0.0015584417f);
        } else {
            ApproachValue(&vars->speed, 0.0f, vars->full_speed * 0.0007894737f);
        }
        dir[0] = FastCos(obj->rot[2]) * vars->speed;
        dir[1] = FastSin(obj->rot[2]) * vars->speed;
        dir[2] = 0;
        add_vectors(&here, g_hero.motion.platform_delta, dir);
        break;
    }
    if (obj->state != 3) {
        if (obj->position[2] <= g_hero.motion.pos[2]) {
            *(VecQuad *)dir = *(VecQuad *)&g_hero.motion;
            if (coll_is_point_inside_bounds(obj, (VecQuad *)dir, vars->limit_y, vars->limit_x)) {
                obj->state = 2;
                return;
            }
        }
        if (obj->state != 3) {
            obj->state = 1;
        }
    }
}
