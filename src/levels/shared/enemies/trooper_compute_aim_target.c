#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "pvars/trooper.h"
#include "structs/hero.h"

typedef int TI128 __attribute__((mode(TI)));


extern float g_trooper_far_aim_distance __attribute__((sda));

extern float math_random_float_range(float, float);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern float vec_distance_xy(void *, void *);

/* The follow camera's target: a riding object's mount point when there is one,
   else the hero's near or far focus (or the watched object's position), raised a bit. */
void trooper_compute_aim_target(Moby *moby)
{
    TrooperVars *vars = moby->pvars;
    Moby *target;
    float pos[4] __attribute__((aligned(16)));
    float ofs[4] __attribute__((aligned(16)));

    if (vars->is_blind != 0 && (target = vars->torso) != 0
        && target->oclass == MOBY_CLASS_MEGACORP_TROOPER_TORSO
        && target->state != MOBY_FREE && target->state != MOBY_DELETED) {
        qcopy(pos, moby->position);
        pos[2] += math_random_float_range(0.0f, 1.0f);
        vec_scale_to_length(ofs, vars->torso->rot_rows, 4.0f);
        FastVecAdd(vars->aim.position, pos, ofs);
        return;
    }
    if (vars->aim.moby == g_hero.moby) {
        if (vec_distance_xy(moby->position, g_hero.motion.pos) > g_trooper_far_aim_distance)
            qcopy(vars->aim.position, g_hero.motion.near_ground_point);
        else
            qcopy(vars->aim.position, g_hero.motion.body_center);
        if (g_hero.state.control_mode == HERO_MODE_CROUCH)
            vars->aim.position[2] += 0.2f;
        else
            vars->aim.position[2] += 0.4f;
    } else {
        qcopy(vars->aim.position, vars->aim.moby->position);
        vars->aim.position[2] += 0.8f;
    }
}
