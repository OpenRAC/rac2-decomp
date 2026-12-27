#include "common.h"
#include "units.h"
#include "pvars/wandering_creature.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/moby.h"

extern Moby *g_moby_pool_start_l02;
extern int g_level_frame_count_l02;
extern void moby_start_idle_anim_variant_pal(u8 *);
extern void anim_start_blended_pal(u8 *, int, int, int);
extern float g_wandering_creature_state_2_score __attribute__((sda));
extern float g_wandering_creature_state_3_score __attribute__((sda));
extern float g_wandering_creature_state_1_score __attribute__((sda));
extern int g_wandering_creature_wave_period __attribute__((sda));
extern float g_wandering_creature_wave_angle_window __attribute__((sda));

/* Updates a wandering creature: wakes when near the hero, then idles, walks and turns to face its path. */
void wandering_creature_update_l02_pal(Moby *moby) {
    float sphere[4];
    float point[4];
    WanderingCreatureVars *vars = moby->pvars;
    Moby *controller;
    float excitement, wave_angle, moby_angle, dx;
    int animation;
    if (!moby_is_state_at_least_2(&g_moby_pool_start_l02[vars->linked_moby])) return;
    *(VecQuad *)point = 0;
    point[0] = moby->position[0];
    point[1] = moby->position[1];
    point[2] = moby->position[2];
    point[3] = 5.0f;
    vec_copy(sphere, point);
    if (fast_bsphere_check(sphere, 255.0f) <= 0) {
        moby->draw_dist = 0;
        return;
    }
    moby->draw_dist = 255;
    moby_start_idle_anim_variant_pal(moby);
    controller = (u8 *)(vars->linked_moby * 0x100 + (int)g_moby_pool_start_l02);
    excitement = *(float *)(controller->pvars + 0x6C);
    switch (moby->state) {
    case MAKTAR_CREATURE_STANDS:
        if (flag_set_first_pending(moby) && moby->next_seq != math_random_int_below(2)) {
            animation = math_random_int_below(2);
            anim_start_blended_pal(moby, animation, 0, 8);
        }
        if (excitement > g_wandering_creature_state_2_score && !math_random_int_below(60)) {
            moby_set_state(moby, MAKTAR_CREATURE_CHEERS, -1);
        } else if (excitement < g_wandering_creature_state_3_score && !math_random_int_below(60)) {
            moby_set_state(moby, MAKTAR_CREATURE_SLEEPS, -1);
        }
        break;
    case MAKTAR_CREATURE_CHEERS:
        if (flag_set_first_pending(moby)) {
            if (moby->next_seq != math_random_int_below(2) + 2) {
                animation = math_random_int_below(2);
                anim_start_blended_pal(moby, animation + 2, 0, 8);
            }
            return;
        }
        if (excitement < g_wandering_creature_state_1_score && !math_random_int_below(60)) moby_set_state(moby, MAKTAR_CREATURE_STANDS, -1);
        break;
    case MAKTAR_CREATURE_SLEEPS:
        wave_angle = ((float)(g_level_frame_count_l02 % g_wandering_creature_wave_period) * -(2 * PI)) / (float)g_wandering_creature_wave_period + PI;
        {
            point[1] = 600.0f;
            point[0] = 500.0f;
            point[2] = 500.0f;
            point[3] = 1.0f;
            dx = moby->position[0] - point[0];
            moby_angle = fast_arc_tan(dx, moby->position[1] - point[1]);
        }
        if (FastDiffRots(moby_angle, wave_angle) < g_wandering_creature_wave_angle_window ||
            FastDiffRots(moby_angle, FastAddRotations(wave_angle, PI)) < g_wandering_creature_wave_angle_window) {
            if (moby->next_seq != 4) anim_start_blended_pal(moby, 4, 0, 8);
        } else if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != math_random_int_below(2)) {
            animation = math_random_int_below(2);
            anim_start_blended_pal(moby, animation, 0, 8);
        }
        if (excitement > g_wandering_creature_state_1_score && !math_random_int_below(60)) moby_set_state(moby, MAKTAR_CREATURE_STANDS, -1);
        break;
    }
}
