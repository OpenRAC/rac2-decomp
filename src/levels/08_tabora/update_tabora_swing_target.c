#include "common.h"
#include "units.h"
#include "pvars/desert_dune_monster.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"

extern Moby *g_moby_pool_start_l08[] MACRO_ADDR;

/* A swinging camera target: unless it is still easing in, it either holds its rest
   point, follows the hero, or jumps to a random point on its anchor's ring. */
void UpdateTaboraSwingTarget(Moby *obj)
{
    DesertDuneMonsterVars *vars = obj->pvars;
    char *target = vars->wander_point;
    float lo, hi, r;
    float c;
    char *anchor;

    if (coll_test_point_against_shapes(target, vars->plane_list_index_1D8, vars->corner_box_index,
                          vars->face_box_index_1DC, -1) != 0)
        return;
    if ((rand() & 1) || vars->mood == 2 || vars->claim_frames != 0) {
        if (vars->handle_1E8 == -1 || (rand() & 1)) {
            qcopy(vars->wander_point, vars->spawn_position);
        } else {
            lo = -PI;
            hi = PI;
            r = 3.0f;
            vars->wander_point[0] = FastCos(math_random_float_range(lo, hi)) * r;
            c = FastSin(math_random_float_range(lo, hi));
            anchor = g_moby_pool_start_l08[0][vars->handle_1E8].position;
            vars->wander_point[1] = c * r;
            vars->wander_point[2] = 0.0f;
            FastVecAdd(vars->wander_point, vars->wander_point, anchor);
        }
    } else {
        qcopy(target, g_hero.motion.pos);
    }
    vars->wander_point[2] += 6.5f;
}
