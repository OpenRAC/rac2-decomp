#include "common.h"
#include "pvars/guard.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern float math_random_float_range(float, float);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern float vec_distance_xy(void *, void *);
extern float g_guard_aim_distance __attribute__((sda));

/* Picks the point the guard aims at. It uses a spot above the object the guard is holding, or
   the hero, or the guard's current target. */
void guard_update_aim_point(Moby *moby) {
    GuardVars *vars = moby->pvars;
    Moby *target;
    Hero *hero;
    Hero *hero_again;
    f32 aim_point[4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));

    if (*(u8 *)((u8 *)vars + 0x30F) != 0 && (target = *(void **)&vars->head_turn.manip.quat[2]) != 0 && target->oclass == 0x114B /* moby class 4427 */
        && target->state != MOBY_FREE && target->state != MOBY_DELETED) {
        qcopy(aim_point, moby->position);
        aim_point[2] += math_random_float_range(0.0f, 1.0f);
        vec_scale_to_length(offset, ((u8 *)*(void **)&vars->head_turn.manip.quat[2]) + 0xC0, 4.0f);
        FastVecAdd(vars->aim.position, aim_point, offset);
        return;
    }
    hero = &g_hero;
    if ((int)(void *)vars->aim.moby == (int)hero->moby) {
        if (g_guard_aim_distance < vec_distance_xy(moby->position, hero->motion.pos)) {
            qcopy(vars->aim.position, hero->motion.near_ground_point);
        } else {
            qcopy(vars->aim.position, hero->motion.body_center);
        }
        hero_again = &g_hero;
        if (hero_again->state.control_mode == HERO_MODE_CROUCH) {
            vars->aim.position[2] += 0.2f;
        } else {
            vars->aim.position[2] += 0.4f;
        }
    } else {
        qcopy(vars->aim.position, ((u8 *)(void *)vars->aim.moby) + 0x10);
        vars->aim.position[2] += 0.8f;
    }
}
