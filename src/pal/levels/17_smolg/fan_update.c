#include "common.h"
#include "units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
/* fan_update_l17_pal, the PAL copy of fan_update_l17: the same C, where 1.0f / 60.0f becomes
   0.020000001f; 0.0011111113f becomes 0.0015584417f; 0.0005555556f becomes
   0.0007894737f. */
#include "pvars/fan.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern f32 g_fan_var_value SDATA(D_L17_001B04BC);

extern s32 coll_is_point_inside_bounds(u8 *obj, VecQuad *a1, f32 f1, f32 f2);
void fan_update_l17_pal(Moby *moby)
{
    FanVars *vars = moby->pvars;
    VecQuad here __attribute__((aligned(16)));
    f32 dir[4] __attribute__((aligned(16)));

    vars->full_speed = g_fan_var_value;
    switch (moby->state) {
    case 0:
        moby->position[2] = moby->position[2] - 0.05f;
        moby->state = 1;
        moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        break;
    case 1:
        break;
    case 2:
        if (!(g_hero.motion.pos[2] < moby->position[2])) {
            break;
        }
        if (!(FastDiffRots(moby->rot[2],
                          fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                      g_hero.motion.pos[1] - moby->position[1])) < DEG(90))) {
            break;
        }
        if (g_hero.grounded_frames != 0) {
            break;
        }
        moby->state = 3;
        vars->speed = 0;
        /* fall through */
    case 3:
        if (g_hero.grounded_frames != 0) {
            moby->state = 1;
            break;
        }
        here = *(VecQuad *)&g_hero.motion;
        if (coll_is_point_inside_bounds(moby, &here, 60.0f, 2.5f)) {
            ApproachValue(&vars->speed, vars->full_speed * (0.020000001f), vars->full_speed * 0.0015584417f);
        } else {
            ApproachValue(&vars->speed, 0.0f, vars->full_speed * 0.0007894737f);
        }
        dir[0] = FastCos(moby->rot[2]) * vars->speed;
        dir[1] = FastSin(moby->rot[2]) * vars->speed;
        dir[2] = 0;
        add_vectors(&here, g_hero.motion.platform_delta, dir);
        break;
    }
    if (moby->state != 3) {
        if (moby->position[2] <= g_hero.motion.pos[2]) {
            vec_copy(dir, &g_hero.motion);
            if (coll_is_point_inside_bounds(moby, (VecQuad *)dir, vars->limit_y, vars->limit_x)) {
                moby->state = 2;
                return;
            }
        }
        if (moby->state != 3) {
            moby->state = 1;
        }
    }
}
