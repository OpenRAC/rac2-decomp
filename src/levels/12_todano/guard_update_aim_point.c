#include "common.h"
#include "structs/moby.h"

extern float math_random_float_range(float, float);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern float vec_distance_xy(void *, void *);
extern u8 g_hero_state[];
extern float g_guard_aim_distance __attribute__((sda));

/* Picks the point the guard aims at. It uses a spot above the object the guard is holding, or
   the hero, or the guard's current target. */
void guard_update_aim_point(Moby *moby) {
    u8 *vars = moby->pvars;
    Moby *target;
    u8 *hero;
    u8 *hero_again;
    f32 aim_point[4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));

    if (vars[0x30F] != 0 && (target = *(u8 **)(vars + 0x2F8)) != 0 && target->oclass == 0x114B /* moby class 4427 */
        && target->state != 0xFE && target->state != 0xFD) {
        qcopy(aim_point, moby->position);
        aim_point[2] += math_random_float_range(0.0f, 1.0f);
        vec_scale_to_length(offset, *(u8 **)(vars + 0x2F8) + 0xC0, 4.0f);
        FastVecAdd(vars + 0x1F0, aim_point, offset);
        return;
    }
    hero = g_hero_state;
    if (*(int *)(vars + 0x200) == *(int *)(hero + 0x2290)) {
        if (g_guard_aim_distance < vec_distance_xy(moby->position, hero + 0x80)) {
            qcopy(vars + 0x1F0, hero + 0xD0);
        } else {
            qcopy(vars + 0x1F0, hero + 0xE0);
        }
        hero_again = g_hero_state;
        if (*(int *)(hero_again + 0x229C) == 0xC) {
            *(f32 *)(vars + 0x1F8) += 0.2f;
        } else {
            *(f32 *)(vars + 0x1F8) += 0.4f;
        }
    } else {
        qcopy(vars + 0x1F0, *(u8 **)(vars + 0x200) + 0x10);
        *(f32 *)(vars + 0x1F8) += 0.8f;
    }
}
