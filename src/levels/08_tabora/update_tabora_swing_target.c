#include "common.h"
#include "pvars/desert_dune_monster.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern s32 coll_test_point_against_shapes(void *, s32, s32, s32, s32);
extern s32 func_001163B0(void);
extern float math_random_float_range(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecAdd(void *, void *, void *);
extern char *g_moby_array[] MACRO_ADDR;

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
    if ((func_001163B0() & 1) || vars->mood == 2 || vars->claim_frames != 0) {
        if (vars->handle_1E8 == -1 || (func_001163B0() & 1)) {
            qcopy(vars->wander_point, vars->spawn_position);
        } else {
            lo = -3.1415927f;
            hi = 3.1415927f;
            r = 3.0f;
            vars->wander_point[0] = FastCos(math_random_float_range(lo, hi)) * r;
            c = FastSin(math_random_float_range(lo, hi));
            anchor = g_moby_array[0] + (vars->handle_1E8 << 8) + 0x10;
            vars->wander_point[1] = c * r;
            vars->wander_point[2] = 0.0f;
            FastVecAdd(vars->wander_point, vars->wander_point, anchor);
        }
    } else {
        qcopy(target, g_hero.motion.pos);
    }
    vars->wander_point[2] += 6.5f;
}
